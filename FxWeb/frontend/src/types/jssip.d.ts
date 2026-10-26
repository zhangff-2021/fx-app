declare module 'jssip' {
  namespace JsSIP {
    interface UAConfiguration {
      uri: string;
      sockets: WebSocketInterface[];
      authorization_user?: string;
      password?: string;
      display_name?: string;
      register?: boolean;
      session_timers?: boolean;
      registrar_server?: string;
      register_expires?: number;
      connection_recovery_min_interval?: number;
      connection_recovery_max_interval?: number;
      no_answer_timeout?: number;
    }

    interface RTCSessionAnswerOptions {
      mediaConstraints?: MediaStreamConstraints;
      rtcAnswerConstraints?: RTCOfferOptions;
      data?: Record<string, unknown>;
    }

    interface RTCSessionCallOptions {
      mediaConstraints?: MediaStreamConstraints;
      rtcOfferConstraints?: RTCOfferOptions;
      mediaStream?: MediaStream;
      data?: Record<string, unknown>;
    }

    interface RTCSessionTerminateOptions {
      status_code?: number;
      reason_phrase?: string;
      body?: string;
    }

    interface HoldOptions {
      success?: () => void;
      failed?: (cause: string) => void;
    }

    interface NameAddrHeader {
      uri: { toString(): string; user?: string; host?: string };
      display_name?: string;
    }

    class RTCSession extends EventEmitter {
      id: string;
      direction: 'incoming' | 'outgoing';
      local_identity: NameAddrHeader;
      remote_identity: NameAddrHeader;
      start_time: Date;
      end_time?: Date;
      connection: RTCPeerConnection;

      answer(options?: RTCSessionAnswerOptions): void;
      terminate(options?: RTCSessionTerminateOptions): void;
      hold(options?: HoldOptions): void;
      unhold(options?: HoldOptions): void;
      mute(options?: { audio?: boolean; video?: boolean }): void;
      unmute(options?: { audio?: boolean; video?: boolean }): void;
      sendDTMF(digit: string, options?: Record<string, unknown>): void;
      sendInfo(content: string, contentType?: string): void;
      isMuted(): { audio: boolean; video: boolean };
      isHeld(): boolean;
    }

    class WebSocketInterface {
      constructor(url: string);
      url: string;
      via_transport: string;
    }

    class Message extends EventEmitter {
      direction: 'incoming' | 'outgoing';
      local_identity: NameAddrHeader;
      remote_identity: NameAddrHeader;
      body: string;
    }

    class UA extends EventEmitter {
      constructor(configuration: UAConfiguration);
      start(): void;
      stop(): void;
      register(): void;
      unregister(): void;
      call(target: string, options?: RTCSessionCallOptions): RTCSession;
      sendMessage(target: string, body: string, options?: Record<string, unknown>): Message;
      isConnected(): boolean;
      isRegistered(): boolean;
    }

    class EventEmitter {
      on(event: string, listener: (...args: any[]) => void): void;
      off(event: string, listener: (...args: any[]) => void): void;
      emit(event: string, ...args: any[]): void;
      removeAllListeners(event?: string): void;
    }

    const debug: {
      enable(namespace: string): void;
      disable(namespace?: string): void;
    } | undefined;

    const version: string;
    const name: string;
  }

  export = JsSIP;
}
