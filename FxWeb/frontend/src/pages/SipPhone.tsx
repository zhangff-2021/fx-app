import React, { useState, useEffect, useRef, useCallback } from 'react';
import {
  Card, Row, Col, Button, Input, Form, Tag, Space,
  List, Typography, Badge, message,
} from 'antd';
import {
  PhoneOutlined, PhoneFilled, MessageOutlined, PoweroffOutlined,
  PauseCircleOutlined, SoundOutlined, DeleteOutlined, SendOutlined,
  CheckCircleOutlined, CloseCircleOutlined, ClockCircleOutlined,
  ArrowUpOutlined, LinkOutlined,
} from '@ant-design/icons';
import sipService, {
  type SipStatus, type CallInfo, type MessageInfo, type SipEvent, type SipConfig,
} from '../services/sipService';

const { Text, Title } = Typography;

const STATUS_CONFIG: Record<SipStatus, { color: string; text: string }> = {
  disconnected: { color: 'default', text: '未连接' },
  connecting: { color: 'processing', text: '连接中...' },
  connected: { color: 'warning', text: '已连接(未注册)' },
  registered: { color: 'success', text: '已注册' },
};

const DIAL_PAD = [
  ['1', '2', '3'],
  ['4', '5', '6'],
  ['7', '8', '9'],
  ['*', '0', '#'],
];

function formatDuration(ms: number): string {
  const totalSec = Math.floor(ms / 1000);
  const min = Math.floor(totalSec / 60);
  const sec = totalSec % 60;
  return `${min.toString().padStart(2, '0')}:${sec.toString().padStart(2, '0')}`;
}

function formatTime(ts: number): string {
  return new Date(ts).toLocaleTimeString('zh-CN', { hour12: false });
}

const SipPhone: React.FC = () => {
  // Connection state
  const [status, setStatus] = useState<SipStatus>('disconnected');
  const [form] = Form.useForm();

  // Call state
  const [callInfo, setCallInfo] = useState<CallInfo | null>(null);
  const [dialNumber, setDialNumber] = useState('');
  const [isMuted, setIsMuted] = useState(false);
  const [isHeld, setIsHeld] = useState(false);
  const [callDuration, setCallDuration] = useState(0);

  // Message state
  const [msgTarget, setMsgTarget] = useState('');
  const [msgBody, setMsgBody] = useState('');
  const [messages, setMessages] = useState<MessageInfo[]>([]);

  // Log state
  const [logs, setLogs] = useState<SipEvent[]>([]);

  // Refs
  const remoteAudioRef = useRef<HTMLAudioElement>(null);
  const callTimerRef = useRef<ReturnType<typeof setInterval> | null>(null);
  const msgListRef = useRef<HTMLDivElement>(null);

  // ---- Event handlers ----

  const handleStatusChange = useCallback((newStatus: unknown) => {
    setStatus(newStatus as SipStatus);
  }, []);

  const handleCallChange = useCallback((info: unknown) => {
    const ci = info as CallInfo | null;
    setCallInfo(ci);

    if (ci?.state === 'answered') {
      setIsMuted(false);
      setIsHeld(false);
    }
  }, []);

  const handleCallEnded = useCallback(() => {
    setCallInfo(null);
    setIsMuted(false);
    setIsHeld(false);
    setCallDuration(0);
    if (remoteAudioRef.current) {
      remoteAudioRef.current.srcObject = null;
    }
  }, []);

  const handleRemoteStream = useCallback((stream: unknown) => {
    if (remoteAudioRef.current) {
      remoteAudioRef.current.srcObject = stream as MediaStream;
      remoteAudioRef.current.play().catch(() => {});
    }
  }, []);

  const handleMessage = useCallback((msg: unknown) => {
    const m = msg as MessageInfo;
    setMessages((prev) => [...prev, m]);
  }, []);

  const handleLog = useCallback(() => {
    setLogs(sipService.getLogs());
  }, []);

  // ---- Lifecycle ----

  useEffect(() => {
    sipService.on('statusChange', handleStatusChange);
    sipService.on('call', handleCallChange);
    sipService.on('callEnded', handleCallEnded);
    sipService.on('remoteStream', handleRemoteStream);
    sipService.on('message', handleMessage);
    sipService.on('log', handleLog);

    // Restore config from localStorage
    const saved = localStorage.getItem('sip_config');
    if (saved) {
      try {
        const cfg = JSON.parse(saved);
        form.setFieldsValue(cfg);
      } catch { /* ignore */ }
    }

    return () => {
      sipService.off('statusChange', handleStatusChange);
      sipService.off('call', handleCallChange);
      sipService.off('callEnded', handleCallEnded);
      sipService.off('remoteStream', handleRemoteStream);
      sipService.off('message', handleMessage);
      sipService.off('log', handleLog);

      if (callTimerRef.current) clearInterval(callTimerRef.current);
    };
  }, [form, handleStatusChange, handleCallChange, handleCallEnded, handleRemoteStream, handleMessage, handleLog]);

  // Call duration timer
  useEffect(() => {
    if (callTimerRef.current) {
      clearInterval(callTimerRef.current);
      callTimerRef.current = null;
    }

    if (callInfo?.state === 'answered' && callInfo.answeredTime) {
      const startTs = callInfo.answeredTime;
      callTimerRef.current = setInterval(() => {
        setCallDuration(Date.now() - startTs);
      }, 1000);
    }

    return () => {
      if (callTimerRef.current) clearInterval(callTimerRef.current);
    };
  }, [callInfo?.state, callInfo?.answeredTime]);

  // Auto-scroll message list
  useEffect(() => {
    if (msgListRef.current) {
      msgListRef.current.scrollTop = msgListRef.current.scrollHeight;
    }
  }, [messages]);

  // ---- Actions ----

  const handleConnect = () => {
    form.validateFields().then((values) => {
      const config: SipConfig = {
        wsUrl: values.wsUrl,
        extension: values.extension,
        password: values.password,
        displayName: values.displayName || values.extension,
        domain: values.domain,
      };
      localStorage.setItem('sip_config', JSON.stringify(config));
      sipService.connect(config);
    });
  };

  const handleDisconnect = () => {
    sipService.disconnect();
  };

  const handleDialPress = (digit: string) => {
    if (callInfo) {
      // Send DTMF during call
      sipService.sendDTMF(digit);
    } else {
      setDialNumber((prev) => prev + digit);
    }
  };

  const handleMakeCall = () => {
    if (!dialNumber.trim()) {
      message.warning('请输入号码');
      return;
    }
    sipService.call(dialNumber.trim()).catch((err) => {
      console.error('[SipPhone] call error:', err);
    });
  };

  const handleAnswer = () => {
    sipService.answer();
  };

  const handleHangup = () => {
    sipService.hangup();
  };

  const handleToggleMute = () => {
    if (isMuted) {
      sipService.unmute();
    } else {
      sipService.mute();
    }
    setIsMuted(!isMuted);
  };

  const handleToggleHold = () => {
    if (isHeld) {
      sipService.unhold();
    } else {
      sipService.hold();
    }
    setIsHeld(!isHeld);
  };

  const handleSendMessage = () => {
    if (!msgTarget.trim() || !msgBody.trim()) {
      message.warning('请输入目标号码和消息内容');
      return;
    }
    sipService.sendMessage(msgTarget.trim(), msgBody.trim());
    setMsgBody('');
  };

  const isRegistered = status === 'registered';
  const isIncomingRinging = callInfo?.direction === 'incoming' && callInfo?.state === 'ringing';
  const isInCall = callInfo !== null && callInfo.state !== 'ended' && callInfo.state !== 'failed';

  return (
    <div>
      {/* Hidden audio element for remote stream */}
      <audio ref={remoteAudioRef} autoPlay />

      {/* Connection Panel */}
      <Card size="small" style={{ marginBottom: 16 }}>
        <Row gutter={16} align="middle">
          <Col flex="auto">
            <Form form={form} layout="inline" size="small">
              <Form.Item
                name="wsUrl"
                label="WebSocket"
                rules={[{ required: true, message: 'WebSocket URL' }]}
                initialValue={`ws://${window.location.hostname}:5066`}
              >
                <Input style={{ width: 220 }} placeholder="ws://server:5066" disabled={status !== 'disconnected'} />
              </Form.Item>
              <Form.Item
                name="domain"
                label="域名"
                rules={[{ required: true, message: 'SIP域名' }]}
                initialValue={window.location.hostname}
              >
                <Input style={{ width: 160 }} placeholder="SIP域名/IP" disabled={status !== 'disconnected'} />
              </Form.Item>
              <Form.Item
                name="extension"
                label="分机号"
                rules={[{ required: true, message: '分机号' }]}
              >
                <Input style={{ width: 120 }} placeholder="分机号" disabled={status !== 'disconnected'} />
              </Form.Item>
              <Form.Item
                name="password"
                label="密码"
                rules={[{ required: true, message: 'SIP密码' }]}
              >
                <Input.Password style={{ width: 130 }} placeholder="SIP密码" disabled={status !== 'disconnected'} />
              </Form.Item>
              <Form.Item name="displayName" label="显示名">
                <Input style={{ width: 120 }} placeholder="显示名称" disabled={status !== 'disconnected'} />
              </Form.Item>
            </Form>
          </Col>
          <Col>
            <Space>
              <Tag color={STATUS_CONFIG[status].color}>
                {STATUS_CONFIG[status].text}
              </Tag>
              {status === 'disconnected' ? (
                <Button type="primary" icon={<LinkOutlined />} onClick={handleConnect}>
                  连接
                </Button>
              ) : (
                <Button danger icon={<PoweroffOutlined />} onClick={handleDisconnect}>
                  断开
                </Button>
              )}
            </Space>
          </Col>
        </Row>
      </Card>

      {/* Main Content */}
      <Row gutter={16}>
        {/* Left: Dial Pad + Call Controls */}
        <Col xs={24} md={12}>
          <Card
            title={
              <Space>
                <PhoneOutlined />
                <span>电话</span>
                {callInfo && (
                  <Tag color={callInfo.state === 'answered' ? 'green' : 'orange'}>
                    {callInfo.direction === 'incoming' ? '呼入' : '呼出'} -{' '}
                    {callInfo.state === 'initiating' && '呼叫中'}
                    {callInfo.state === 'ringing' && '振铃中'}
                    {callInfo.state === 'answered' && formatDuration(callDuration)}
                  </Tag>
                )}
              </Space>
            }
            size="small"
          >
            {/* Remote number display */}
            <div style={{ textAlign: 'center', marginBottom: 16 }}>
              {callInfo ? (
                <div>
                  <Title level={4} style={{ margin: 0 }}>
                    {callInfo.remoteNumber}
                  </Title>
                  <Text type="secondary">
                    {callInfo.state === 'answered'
                      ? formatDuration(callDuration)
                      : callInfo.state === 'ringing'
                      ? '振铃中...'
                      : '呼叫中...'}
                  </Text>
                </div>
              ) : (
                <Input
                  size="large"
                  value={dialNumber}
                  onChange={(e) => setDialNumber(e.target.value)}
                  placeholder="输入号码"
                  style={{ fontSize: 20, textAlign: 'center', maxWidth: 320 }}
                  suffix={
                    dialNumber ? (
                      <DeleteOutlined
                        style={{ cursor: 'pointer' }}
                        onClick={() => setDialNumber((p) => p.slice(0, -1))}
                      />
                    ) : null
                  }
                />
              )}
            </div>

            {/* Dial Pad */}
            <div style={{ maxWidth: 280, margin: '0 auto' }}>
              {DIAL_PAD.map((row, ri) => (
                <Row key={ri} gutter={8} style={{ marginBottom: 8 }}>
                  {row.map((digit) => (
                    <Col span={8} key={digit}>
                      <Button
                        block
                        size="large"
                        style={{ height: 52, fontSize: 20 }}
                        onClick={() => handleDialPress(digit)}
                      >
                        {digit}
                      </Button>
                    </Col>
                  ))}
                </Row>
              ))}

              {/* Action buttons */}
              <Row gutter={8} style={{ marginTop: 8 }}>
                {!isInCall ? (
                  <Col span={24}>
                    <Button
                      type="primary"
                      icon={<PhoneOutlined />}
                      block
                      size="large"
                      style={{ height: 48, background: '#52c41a', borderColor: '#52c41a' }}
                      disabled={!isRegistered || !dialNumber}
                      onClick={handleMakeCall}
                    >
                      呼叫
                    </Button>
                  </Col>
                ) : (
                  <>
                    {isIncomingRinging ? (
                      <Col span={12}>
                        <Button
                          type="primary"
                          icon={<PhoneFilled />}
                          block
                          size="large"
                          style={{ height: 48, background: '#52c41a', borderColor: '#52c41a' }}
                          onClick={handleAnswer}
                        >
                          接听
                        </Button>
                      </Col>
                    ) : null}
                    <Col span={isIncomingRinging ? 12 : 24}>
                      <Button
                        danger
                        icon={<CloseCircleOutlined />}
                        block
                        size="large"
                        style={{ height: 48 }}
                        onClick={handleHangup}
                      >
                        {isIncomingRinging ? '拒绝' : '挂断'}
                      </Button>
                    </Col>
                    {!isIncomingRinging && callInfo?.state === 'answered' && (
                      <>
                        <Col span={12} style={{ marginTop: 8 }}>
                          <Button
                            block
                            size="large"
                            icon={isMuted ? <SoundOutlined /> : <PauseCircleOutlined />}
                            type={isMuted ? 'primary' : 'default'}
                            danger={isMuted}
                            onClick={handleToggleMute}
                          >
                            {isMuted ? '取消静音' : '静音'}
                          </Button>
                        </Col>
                        <Col span={12} style={{ marginTop: 8 }}>
                          <Button
                            block
                            size="large"
                            icon={<PauseCircleOutlined />}
                            type={isHeld ? 'primary' : 'default'}
                            danger={isHeld}
                            onClick={handleToggleHold}
                          >
                            {isHeld ? '恢复' : '保持'}
                          </Button>
                        </Col>
                      </>
                    )}
                  </>
                )}
              </Row>
            </div>
          </Card>
        </Col>

        {/* Right: Instant Messaging */}
        <Col xs={24} md={12}>
          <Card
            title={
              <Space>
                <MessageOutlined />
                <span>即时消息</span>
                <Badge count={messages.length} style={{ backgroundColor: '#1890ff' }} />
              </Space>
            }
            size="small"
            extra={
              messages.length > 0 && (
                <Button size="small" type="text" onClick={() => setMessages([])}>
                  清空
                </Button>
              )
            }
          >
            {/* Message list */}
            <div
              ref={msgListRef}
              style={{
                height: 320,
                overflowY: 'auto',
                marginBottom: 12,
                padding: '8px 0',
                background: '#fafafa',
                borderRadius: 4,
              }}
            >
              {messages.length === 0 ? (
                <div style={{ textAlign: 'center', padding: 40, color: '#999' }}>
                  <MessageOutlined style={{ fontSize: 32, marginBottom: 8 }} />
                  <div>暂无消息</div>
                  <div style={{ fontSize: 12 }}>注册后可发送和接收 SIP 即时消息</div>
                </div>
              ) : (
                <List
                  size="small"
                  dataSource={messages}
                  renderItem={(msg) => (
                    <List.Item
                      style={{
                        flexDirection: 'column',
                        alignItems: msg.direction === 'sent' ? 'flex-end' : 'flex-start',
                        padding: '4px 12px',
                        border: 'none',
                      }}
                    >
                      <div style={{
                        display: 'flex',
                        justifyContent: msg.direction === 'sent' ? 'flex-end' : 'flex-start',
                        width: '100%',
                        gap: 8,
                      }}>
                        {msg.direction === 'received' && (
                          <Tag color="blue" style={{ flexShrink: 0 }}>{msg.remoteNumber}</Tag>
                        )}
                        <div style={{
                          maxWidth: '70%',
                          padding: '6px 12px',
                          borderRadius: 8,
                          background: msg.direction === 'sent' ? '#e6f7ff' : '#fff',
                          border: '1px solid #f0f0f0',
                          wordBreak: 'break-word',
                        }}>
                          {msg.body}
                        </div>
                        {msg.direction === 'sent' && (
                          <Tag color="green" style={{ flexShrink: 0 }}>我</Tag>
                        )}
                      </div>
                      <Text type="secondary" style={{ fontSize: 11 }}>
                        {formatTime(msg.timestamp)}
                      </Text>
                    </List.Item>
                  )}
                />
              )}
            </div>

            {/* Send message form */}
            <Space.Compact style={{ width: '100%' }}>
              <Input
                style={{ width: 120 }}
                placeholder="目标号码"
                value={msgTarget}
                onChange={(e) => setMsgTarget(e.target.value)}
                disabled={!isRegistered}
              />
              <Input
                style={{ flex: 1 }}
                placeholder="输入消息..."
                value={msgBody}
                onChange={(e) => setMsgBody(e.target.value)}
                disabled={!isRegistered}
                onPressEnter={handleSendMessage}
              />
              <Button
                type="primary"
                icon={<SendOutlined />}
                disabled={!isRegistered || !msgTarget || !msgBody}
                onClick={handleSendMessage}
              >
                发送
              </Button>
            </Space.Compact>
          </Card>
        </Col>
      </Row>

      {/* Event Log */}
      <Card
        title={
          <Space>
            <ClockCircleOutlined />
            <span>事件日志</span>
          </Space>
        }
        size="small"
        style={{ marginTop: 16 }}
        extra={
          logs.length > 0 && (
            <Button size="small" type="text" icon={<DeleteOutlined />} onClick={() => { sipService.clearLogs(); setLogs([]); }}>
              清空
            </Button>
          )
        }
      >
        <div style={{
          height: 200,
          overflowY: 'auto',
          fontFamily: 'monospace',
          fontSize: 12,
          background: '#1e1e1e',
          color: '#d4d4d4',
          padding: 12,
          borderRadius: 4,
        }}>
          {logs.length === 0 ? (
            <div style={{ color: '#666' }}>等待事件...</div>
          ) : (
            logs.map((log, i) => (
              <div key={i} style={{ marginBottom: 2 }}>
                <span style={{ color: '#858585' }}>[{formatTime(log.timestamp)}]</span>{' '}
                <span style={{
                  color: log.type === 'error' ? '#f44747' :
                         log.type === 'warn' ? '#cca700' :
                         log.type === 'info' ? '#6fb3fa' : '#d4d4d4',
                }}>
                  {log.type === 'error' && <CloseCircleOutlined />}
                  {log.type === 'warn' && <CheckCircleOutlined />}
                  {log.type === 'info' && <ArrowUpOutlined />}
                </span>{' '}
                {typeof log.data === 'string' ? log.data : JSON.stringify(log.data)}
              </div>
            ))
          )}
        </div>
      </Card>
    </div>
  );
};

export default SipPhone;
