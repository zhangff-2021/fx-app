import JsSIP from 'jssip';

// Suppress JsSIP internal console output
if (JsSIP.debug) {
  JsSIP.debug.disable('JsSIP:*');
}

export type SipStatus = 'disconnected' | 'connecting' | 'connected' | 'registered';
export type CallDirection = 'outgoing' | 'incoming';
export type CallState = 'initiating' | 'ringing' | 'answered' | 'ended' | 'failed';

export interface SipConfig {
  wsUrl: string;
  extension: string;
  password: string;
  displayName: string;
  domain: string;
}

export interface SipEvent {
  type: string;
  data?: unknown;
  timestamp: number;
}

export interface CallInfo {
  id: string;
  direction: CallDirection;
  state: CallState;
  remoteUri: string;
  remoteNumber: string;
  startTime: number;
  answeredTime?: number;
  endTime?: number;
}

export interface MessageInfo {
  id: string;
  direction: 'sent' | 'received';
  remoteUri: string;
  remoteNumber: string;
  body: string;
  timestamp: number;
}

type EventCallback = (...args: unknown[]) => void;

function extractNumber(uri: string): string {
  const match = uri.match(/sip:([^@>]+)/);
  return match ? match[1] : uri;
}

class SipService {
  private ua: JsSIP.UA | null = null;
  private currentSession: JsSIP.RTCSession | null = null;
  private localStream: MediaStream | null = null;
  private listeners: Map<string, Set<EventCallback>> = new Map();
  private _status: SipStatus = 'disconnected';
  private _callInfo: CallInfo | null = null;
  private _config: SipConfig | null = null;
  private eventLog: SipEvent[] = [];

  get status(): SipStatus {
    return this._status;
  }

  get callInfo(): CallInfo | null {
    return this._callInfo;
  }

  get config(): SipConfig | null {
    return this._config;
  }

  get isInCall(): boolean {
    return this.currentSession !== null && this._callInfo?.state !== 'ended';
  }

  on(event: string, callback: EventCallback): void {
    if (!this.listeners.has(event)) {
      this.listeners.set(event, new Set());
    }
    this.listeners.get(event)!.add(callback);
  }

  off(event: string, callback: EventCallback): void {
    this.listeners.get(event)?.delete(callback);
  }

  private emit(event: string, ...args: unknown[]): void {
    this.listeners.get(event)?.forEach((cb) => {
      try {
        cb(...args);
      } catch (e) {
        console.error(`SIP event handler error [${event}]:`, e);
      }
    });
  }

  private addLog(type: string, data?: unknown): void {
    const entry: SipEvent = { type, data, timestamp: Date.now() };
    this.eventLog.unshift(entry);
    if (this.eventLog.length > 200) {
      this.eventLog.length = 200;
    }
    this.emit('log', entry);
  }

  private setStatus(status: SipStatus): void {
    this._status = status;
    this.emit('statusChange', status);
  }

  connect(config: SipConfig): void {
    if (this.ua) {
      this.disconnect();
    }

    this._config = config;
    const sipUri = `sip:${config.extension}@${config.domain}`;

    this.addLog('info', `Connecting to ${config.wsUrl}...`);
    this.setStatus('connecting');

    try {
      const socket = new JsSIP.WebSocketInterface(config.wsUrl);
      this.ua = new JsSIP.UA({
        uri: sipUri,
        sockets: [socket],
        authorization_user: config.extension,
        password: config.password,
        display_name: config.displayName || config.extension,
        register: true,
        session_timers: false,
        registrar_server: `sip:${config.domain}`,
      });
    } catch (e) {
      this.addLog('error', `Failed to create UA: ${e}`);
      this.setStatus('disconnected');
      return;
    }

    this.ua.on('connected', () => {
      this.addLog('info', 'WebSocket connected');
      this.setStatus('connected');
    });

    this.ua.on('disconnected', (data: { error?: boolean; transport_error?: boolean }) => {
      if (data?.error || data?.transport_error) {
        this.addLog('error', 'WebSocket disconnected unexpectedly');
      } else {
        this.addLog('info', 'WebSocket disconnected');
      }
      this.setStatus('disconnected');
      this._config = null;
    });

    this.ua.on('registered', () => {
      this.addLog('info', `Registered as ${config.extension}@${config.domain}`);
      this.setStatus('registered');
    });

    this.ua.on('unregistered', () => {
      this.addLog('info', 'Unregistered');
      if (this._status === 'registered') {
        this.setStatus('connected');
      }
    });

    this.ua.on('registrationFailed', (data: { cause?: string; response?: { status_code?: number; reason_phrase?: string } }) => {
      const reason = data?.response?.reason_phrase || data?.cause || 'unknown';
      this.addLog('error', `Registration failed: ${reason}`);
      this.setStatus('connected');
    });

    this.ua.on('newRTCSession', (data: { session: JsSIP.RTCSession; request?: { method?: string } }) => {
      if (data.request?.method === 'INVITE') {
        this.handleIncomingCall(data.session);
      }
    });

    this.ua.on('newMessage', (data: { message: JsSIP.Message; request?: { method?: string } }) => {
      if (data.request?.method === 'MESSAGE') {
        this.handleIncomingMessage(data.message);
      }
    });

    this.ua.start();
  }

  disconnect(): void {
    if (this.currentSession) {
      this.hangup();
    }
    if (this.localStream) {
      this.localStream.getTracks().forEach((t) => t.stop());
      this.localStream = null;
    }
    if (this.ua) {
      try {
        this.ua.unregister();
        this.ua.stop();
      } catch {
        // Ignore cleanup errors
      }
      this.ua = null;
    }
    this._status = 'disconnected';
    this._config = null;
    this.emit('statusChange', 'disconnected');
    this.addLog('info', 'Disconnected');
  }

  async call(target: string): Promise<void> {
    if (!this.ua || this._status !== 'registered') {
      this.addLog('error', 'Not registered');
      return;
    }
    if (this.currentSession) {
      this.addLog('error', 'Already in a call');
      return;
    }

    const targetUri = target.includes('@') ? `sip:${target}` : `sip:${target}@${this._config?.domain}`;

    this.addLog('info', `Calling ${target}...`);

    // Pre-acquire microphone to get clear error if permission denied
    let stream: MediaStream;
    try {
      stream = await navigator.mediaDevices.getUserMedia({ audio: true, video: false });
      this.localStream = stream;
      this.addLog('info', 'Microphone acquired');
    } catch (err) {
      const msg = err instanceof Error ? err.message : String(err);
      this.addLog('error', `Microphone access denied: ${msg}`);
      console.error('[SIP] getUserMedia failed:', err);
      return;
    }

    try {
      const session = this.ua.call(targetUri, {
        mediaStream: stream,
        rtcOfferConstraints: {
          iceRestart: false,
        },
      });
      this.setupOutgoingSession(session, target);
    } catch (e) {
      this.addLog('error', `Call failed: ${e}`);
      console.error('[SIP] ua.call() threw:', e);
      // Release stream on failure
      stream.getTracks().forEach((t) => t.stop());
    }
  }

  private setupOutgoingSession(session: JsSIP.RTCSession, target: string): void {
    this._callInfo = {
      id: session.id,
      direction: 'outgoing',
      state: 'initiating',
      remoteUri: session.remote_identity?.uri?.toString() || target,
      remoteNumber: target,
      startTime: Date.now(),
    };
    this.currentSession = session;
    this.emit('call', this._callInfo);

    session.on('sending', () => {
      this.addLog('info', 'INVITE sent to server');
    });

    session.on('getusermediafailed', (error: unknown) => {
      this.addLog('error', `getUserMedia failed: ${error}`);
      console.error('[SIP] getusermediafailed:', error);
    });

    session.on('progress', () => {
      if (this._callInfo) {
        this._callInfo.state = 'ringing';
        this.emit('call', { ...this._callInfo });
      }
      this.addLog('info', 'Ringing...');
    });

    session.on('accepted', () => {
      if (this._callInfo) {
        this._callInfo.state = 'answered';
        this._callInfo.answeredTime = Date.now();
        this.emit('call', { ...this._callInfo });
      }
      this.addLog('info', 'Call answered');
    });

    session.on('confirmed', () => {
      this.addLog('info', 'Call confirmed');
    });

    session.on('failed', (data: { cause?: string }) => {
      this.addLog('error', `Call failed: ${data?.cause || 'unknown'}`);
      this.clearCall('failed');
    });

    session.on('ended', () => {
      this.addLog('info', 'Call ended');
      this.clearCall('ended');
    });

    // FX-fix: 'peerstream' is based on the removed RTCPeerConnection.getRemoteStreams()
    // API and never fires on Chrome/Edge 89+. Use 'peerconnection' + ontrack instead.
    this.bindRemoteStreamFromPeerConnection(session);
  }

  private handleIncomingCall(session: JsSIP.RTCSession): void {
    const remoteNumber = extractNumber(session.remote_identity?.uri?.toString() || 'unknown');
    this.addLog('info', `Incoming call from ${remoteNumber}`);

    if (this.currentSession) {
      this.addLog('warn', 'Rejecting: already in a call');
      session.terminate({ status_code: 486, reason_phrase: 'Busy Here' });
      return;
    }

    this.currentSession = session;
    this._callInfo = {
      id: session.id,
      direction: 'incoming',
      state: 'ringing',
      remoteUri: session.remote_identity?.uri?.toString() || 'unknown',
      remoteNumber,
      startTime: Date.now(),
    };
    this.emit('call', this._callInfo);
    this.emit('incomingCall', this._callInfo);

    session.on('accepted', () => {
      if (this._callInfo) {
        this._callInfo.state = 'answered';
        this._callInfo.answeredTime = Date.now();
        this.emit('call', { ...this._callInfo });
      }
      this.addLog('info', 'Call answered');
    });

    session.on('confirmed', () => {
      this.addLog('info', 'Call confirmed');
    });

    session.on('failed', (data: { cause?: string }) => {
      this.addLog('error', `Call failed: ${data?.cause || 'unknown'}`);
      this.clearCall('failed');
    });

    session.on('ended', () => {
      this.addLog('info', 'Call ended');
      this.clearCall('ended');
    });

    // FX-fix: same as setupOutgoingSession — use peerconnection + ontrack.
    this.bindRemoteStreamFromPeerConnection(session);
  }

  /**
   * FX-fix: JsSIP's `peerstream` event relies on the removed
   * RTCPeerConnection.getRemoteStreams() API and never fires on modern
   * Chrome/Edge. Hook `ontrack` on the underlying RTCPeerConnection instead.
   *
   * Two timing pitfalls the previous fix missed:
   *  1) Outgoing call: JsSIP's RTCSession constructor synchronously creates
   *     the PC and emits `peerconnection` BEFORE our handler can subscribe.
   *     Use the public `session.connection` getter instead of the event.
   *  2) Incoming call: the PC is created later, inside `answer()`. The
   *     `peerconnection` event DOES fire after our subscription, so listen
   *     for it only when `session.connection` is null.
   *  3) Race window: in rare cases `ontrack` can already have fired by the
   *     time we attach. Walk `pc.getReceivers()` to recover the inbound
   *     audio track(s) and synthesize a MediaStream from them.
   */
  private bindRemoteStreamFromPeerConnection(session: JsSIP.RTCSession): void {
    const attachOnTrack = (pc: RTCPeerConnection) => {
      // Guard against double-binding on renegotiation.
      const tagged = pc as RTCPeerConnection & { _fxOnTrackBound?: boolean };
      if (tagged._fxOnTrackBound) return;
      tagged._fxOnTrackBound = true;

      pc.ontrack = (event: RTCTrackEvent) => {
        const streamFromEvent =
          event.streams && event.streams.length > 0
            ? event.streams[0]
            : new MediaStream([event.track]);
        this.addLog(
          'info',
          `Inbound track via ontrack: kind=${event.track.kind} streamId=${streamFromEvent.id}`,
        );
        this.emit('remoteStream', streamFromEvent);
      };

      // Fallback for the race where ontrack already fired (or for browsers
      // that don't dispatch ontrack reliably on already-attached PCs).
      try {
        const receivers = pc.getReceivers ? pc.getReceivers() : [];
        const audioTracks = receivers
          .map((r) => r.track)
          .filter((t): t is MediaStreamTrack => !!t && t.kind === 'audio');
        if (audioTracks.length > 0) {
          const recovered = new MediaStream(audioTracks);
          this.addLog(
            'info',
            `Recovered ${audioTracks.length} inbound audio track(s) from PC receivers (trackId=${audioTracks[0].id})`,
          );
          this.emit('remoteStream', recovered);
        }
      } catch (err) {
        this.addLog('warn', `getReceivers() failed: ${err}`);
      }
    };

    // Outgoing call: PC is already created by the time we get the session.
    const existingPc = session.connection;
    if (existingPc) {
      this.addLog('info', `Binding ontrack to existing PC (outgoing)`);
      attachOnTrack(existingPc);
      return;
    }

    // Incoming call: PC doesn't exist until answer() is invoked; the
    // `peerconnection` event will fire then.
    this.addLog('info', `PC not yet created; subscribing to peerconnection event (incoming)`);
    session.on('peerconnection', (data: { peerconnection: RTCPeerConnection }) => {
      if (data?.peerconnection) {
        attachOnTrack(data.peerconnection);
      }
    });
  }

  answer(): void {
    if (!this.currentSession || this._callInfo?.direction !== 'incoming') return;

    this.currentSession.answer({
      mediaConstraints: { audio: true, video: false },
    });
    this.addLog('info', 'Answering call...');
  }

  hangup(): void {
    if (!this.currentSession) return;

    try {
      if (this._callInfo?.state === 'ringing' && this._callInfo?.direction === 'incoming') {
        this.currentSession.terminate({ status_code: 603, reason_phrase: 'Decline' });
      } else {
        this.currentSession.terminate();
      }
    } catch {
      // Session may already be terminated
      this.clearCall('ended');
    }
  }

  hold(): void {
    if (!this.currentSession) return;
    this.currentSession.hold({
      success: () => {
        this.addLog('info', 'Call held');
        this.emit('hold', true);
      },
    });
  }

  unhold(): void {
    if (!this.currentSession) return;
    this.currentSession.unhold({
      success: () => {
        this.addLog('info', 'Call resumed');
        this.emit('hold', false);
      },
    });
  }

  mute(): void {
    if (!this.currentSession) return;
    this.currentSession.mute({ audio: true });
    this.addLog('info', 'Muted');
    this.emit('mute', true);
  }

  unmute(): void {
    if (!this.currentSession) return;
    this.currentSession.unmute({ audio: true });
    this.addLog('info', 'Unmuted');
    this.emit('mute', false);
  }

  sendDTMF(digit: string): void {
    if (!this.currentSession) return;
    this.currentSession.sendDTMF(digit);
  }

  sendMessage(target: string, body: string): void {
    if (!this.ua || this._status !== 'registered') {
      this.addLog('error', 'Not registered');
      return;
    }

    const targetUri = target.includes('@') ? `sip:${target}` : `sip:${target}@${this._config?.domain}`;

    const message = this.ua.sendMessage(targetUri, body);
    const remoteNumber = extractNumber(targetUri);

    this.emit('message', {
      id: `${Date.now()}-${Math.random().toString(36).slice(2, 8)}`,
      direction: 'sent',
      remoteUri: targetUri,
      remoteNumber,
      body,
      timestamp: Date.now(),
    } as MessageInfo);

    message.on('failed', (data: { cause?: string }) => {
      this.addLog('error', `Message failed: ${data?.cause || 'unknown'}`);
    });

    this.addLog('info', `Message sent to ${remoteNumber}`);
  }

  private handleIncomingMessage(message: JsSIP.Message): void {
    const body = message.body || '';
    const remoteNumber = extractNumber(message.remote_identity?.uri?.toString() || 'unknown');

    this.emit('message', {
      id: `${Date.now()}-${Math.random().toString(36).slice(2, 8)}`,
      direction: 'received',
      remoteUri: message.remote_identity?.uri?.toString() || 'unknown',
      remoteNumber,
      body,
      timestamp: Date.now(),
    } as MessageInfo);

    this.addLog('info', `Message from ${remoteNumber}: ${body}`);
  }

  private clearCall(state: CallState): void {
    if (this._callInfo) {
      this._callInfo.state = state;
      this._callInfo.endTime = Date.now();
      this.emit('call', { ...this._callInfo });
      this.emit('callEnded', this._callInfo);
    }
    if (this.localStream) {
      this.localStream.getTracks().forEach((t) => t.stop());
      this.localStream = null;
    }
    this.currentSession = null;
    this._callInfo = null;
  }

  getLogs(): SipEvent[] {
    return [...this.eventLog];
  }

  clearLogs(): void {
    this.eventLog = [];
    this.emit('log', null);
  }
}

const sipService = new SipService();
export default sipService;
