import React, { useState } from 'react';
import { Card, Form, Input, Button, Tabs, message } from 'antd';
import { PhoneOutlined, ControlOutlined, SoundOutlined, NumberOutlined } from '@ant-design/icons';
import { callApi } from '../services/api';

const { TabPane } = Tabs;

const CallManagement: React.FC = () => {
  const [loading, setLoading] = useState(false);
  const [result, setResult] = useState<any>(null);

  const handleCallIn = async (values: any) => {
    setLoading(true);
    try {
      const res: any = await callApi.callIn(values);
      setResult(res);
      message.success('呼入指令已发送');
    } catch (err: any) {
      message.error(`操作失败: ${err.message}`);
    } finally {
      setLoading(false);
    }
  };

  const handleCallOut = async (values: any) => {
    setLoading(true);
    try {
      const res: any = await callApi.callOut(values);
      setResult(res);
      message.success('呼出指令已发送');
    } catch (err: any) {
      message.error(`操作失败: ${err.message}`);
    } finally {
      setLoading(false);
    }
  };

  const handleCallControl = async (values: any) => {
    setLoading(true);
    try {
      const res: any = await callApi.control(values);
      setResult(res);
      message.success('呼叫控制指令已发送');
    } catch (err: any) {
      message.error(`操作失败: ${err.message}`);
    } finally {
      setLoading(false);
    }
  };

  const handleMediaControl = async (values: any) => {
    setLoading(true);
    try {
      const res: any = await callApi.media(values);
      setResult(res);
      message.success('媒体控制指令已发送');
    } catch (err: any) {
      message.error(`操作失败: ${err.message}`);
    } finally {
      setLoading(false);
    }
  };

  const handleDtmfControl = async (values: any) => {
    setLoading(true);
    try {
      const res: any = await callApi.dtmf(values);
      setResult(res);
      message.success('DTMF控制指令已发送');
    } catch (err: any) {
      message.error(`操作失败: ${err.message}`);
    } finally {
      setLoading(false);
    }
  };

  const ChannelFields = () => (
    <>
      <Form.Item name="channel_name" label="通道名称" rules={[{ required: true }]}>
        <Input placeholder="100000@58.240.254.106:25608" />
      </Form.Item>
      <Form.Item name="channel_uuid" label="通道UUID" rules={[{ required: true }]}>
        <Input placeholder="000205c2" />
      </Form.Item>
      <Form.Item name="msg_key" label="消息Key">
        <Input placeholder="conf_1565664911_33d22dc3" />
      </Form.Item>
      <Form.Item name="src_mq_id" label="源MQ ID">
        <Input placeholder="G_CAP_0:G_CAP_0" />
      </Form.Item>
    </>
  );

  const InviteFields = () => (
    <>
      <Form.Item name="invite_contact" label="Invite Contact" rules={[{ required: true }]}>
        <Input placeholder="<sip:100000@172.19.85.209:9080>" />
      </Form.Item>
      <Form.Item name="invite_from_uri" label="Invite From URI" rules={[{ required: true }]}>
        <Input placeholder="sip:172.19.85.209:9000" />
      </Form.Item>
      <Form.Item name="invite_from_display" label="显示名称">
        <Input placeholder="displayname" />
      </Form.Item>
      <Form.Item name="invite_route_uri" label="Invite Route URI" rules={[{ required: true }]}>
        <Input placeholder="sip:172.19.85.209:9000" />
      </Form.Item>
    </>
  );

  return (
    <div>
      <Card>
        <Tabs defaultActiveKey="callin">
          <TabPane tab={<span><PhoneOutlined /> 呼入</span>} key="callin">
            <Form layout="vertical" onFinish={handleCallIn}>
              <ChannelFields />
              <InviteFields />
              <Button type="primary" htmlType="submit" loading={loading} icon={<PhoneOutlined />}>
                发送呼入指令
              </Button>
            </Form>
          </TabPane>

          <TabPane tab={<span><PhoneOutlined /> 呼出</span>} key="callout">
            <Form layout="vertical" onFinish={handleCallOut}>
              <ChannelFields />
              <InviteFields />
              <Button type="primary" htmlType="submit" loading={loading} icon={<PhoneOutlined />}>
                发送呼出指令
              </Button>
            </Form>
          </TabPane>

          <TabPane tab={<span><ControlOutlined /> 呼叫控制</span>} key="control">
            <Form layout="vertical" onFinish={handleCallControl}>
              <ChannelFields />
              <Form.Item name="control_act" label="控制动作" rules={[{ required: true }]}>
                <Input placeholder="sip:172.19.85.209:9000" />
              </Form.Item>
              <Button type="primary" htmlType="submit" loading={loading} icon={<ControlOutlined />}>
                发送控制指令
              </Button>
            </Form>
          </TabPane>

          <TabPane tab={<span><SoundOutlined /> 媒体控制</span>} key="media">
            <Form layout="vertical" onFinish={handleMediaControl}>
              <ChannelFields />
              <Form.Item name="control_act" label="控制动作" rules={[{ required: true }]}>
                <Input placeholder="媒体控制参数" />
              </Form.Item>
              <Form.Item name="peer_uuid" label="Peer UUID">
                <Input placeholder="对端UUID（混音/录音时使用）" />
              </Form.Item>
              <Button type="primary" htmlType="submit" loading={loading} icon={<SoundOutlined />}>
                发送媒体指令
              </Button>
            </Form>
          </TabPane>

          <TabPane tab={<span><NumberOutlined /> DTMF</span>} key="dtmf">
            <Form layout="vertical" onFinish={handleDtmfControl}>
              <ChannelFields />
              <Form.Item name="control_act" label="DTMF动作" rules={[{ required: true }]}>
                <Input placeholder="DTMF控制参数" />
              </Form.Item>
              <Button type="primary" htmlType="submit" loading={loading} icon={<NumberOutlined />}>
                发送DTMF指令
              </Button>
            </Form>
          </TabPane>
        </Tabs>
      </Card>

      {result && (
        <Card title="操作结果" style={{ marginTop: 16 }}>
          <pre style={{ background: '#f5f5f5', padding: 16, borderRadius: 4, overflow: 'auto' }}>
            {JSON.stringify(result, null, 2)}
          </pre>
        </Card>
      )}
    </div>
  );
};

export default CallManagement;
