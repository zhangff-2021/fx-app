import React, { useEffect, useState } from 'react';
import { Card, Table, Button, Modal, Form, Input, InputNumber, Switch, Select, message, Popconfirm, Space, Tag } from 'antd';
import { PlusOutlined, DeleteOutlined, PlayCircleOutlined, PauseCircleOutlined, ReloadOutlined } from '@ant-design/icons';
import { gatewayApi } from '../services/api';

const { Option } = Select;

const GatewayManagement: React.FC = () => {
  const [gateways, setGateways] = useState<any[]>([]);
  const [loading, setLoading] = useState(false);
  const [modalVisible, setModalVisible] = useState(false);
  const [editingGateway, setEditingGateway] = useState<string | null>(null);
  const [form] = Form.useForm();

  useEffect(() => {
    loadGateways();
  }, []);

  const loadGateways = async () => {
    setLoading(true);
    try {
      const res: any = await gatewayApi.list();
      setGateways(res.data?.gateways || []);
    } catch (err: any) {
      message.error(`加载网关列表失败: ${err.message}`);
    } finally {
      setLoading(false);
    }
  };

  const handleAdd = () => {
    setEditingGateway(null);
    form.resetFields();
    setModalVisible(true);
  };

  const handleEdit = (record: any) => {
    setEditingGateway(record.gateway_name);
    form.setFieldsValue(record);
    setModalVisible(true);
  };

  const handleSave = async () => {
    try {
      const values = await form.validateFields();
      if (editingGateway) {
        await gatewayApi.update(editingGateway, values);
        message.success('网关已更新');
      } else {
        await gatewayApi.add(values);
        message.success('网关已添加');
      }
      setModalVisible(false);
      loadGateways();
    } catch (err: any) {
      message.error(`操作失败: ${err.message}`);
    }
  };

  const handleDelete = async (name: string) => {
    try {
      await gatewayApi.delete(name);
      message.success(`网关 ${name} 已删除`);
      loadGateways();
    } catch (err: any) {
      message.error(`删除失败: ${err.message}`);
    }
  };

  const handleControl = async (name: string, action: string) => {
    try {
      await gatewayApi.control(name, action);
      message.success(`${action} 指令已发送至网关 ${name}`);
      loadGateways();
    } catch (err: any) {
      message.error(`控制操作失败: ${err.message}`);
    }
  };

  const columns = [
    { title: '网关名称', dataIndex: 'gateway_name', key: 'gateway_name' },
    { title: 'IP地址', dataIndex: 'gateway_ip', key: 'gateway_ip' },
    { title: '端口', dataIndex: 'gateway_port', key: 'gateway_port' },
    { title: '传输协议', dataIndex: 'transport', key: 'transport' },
    {
      title: '注册',
      dataIndex: 'register_flag',
      key: 'register_flag',
      render: (val: boolean) => <Tag color={val ? 'green' : 'default'}>{val ? '是' : '否'}</Tag>,
    },
    {
      title: '状态',
      dataIndex: 'status',
      key: 'status',
      render: (status: string) => (
        <Tag color={status === 'active' ? 'green' : status === 'inactive' ? 'red' : 'default'}>
          {status || 'unknown'}
        </Tag>
      ),
    },
    {
      title: '操作',
      key: 'actions',
      render: (_: any, record: any) => (
        <Space>
          <Button size="small" icon={<PlayCircleOutlined />} onClick={() => handleControl(record.gateway_name, 'start')}>启动</Button>
          <Button size="small" icon={<PauseCircleOutlined />} onClick={() => handleControl(record.gateway_name, 'stop')}>停止</Button>
          <Button size="small" icon={<ReloadOutlined />} onClick={() => handleControl(record.gateway_name, 'restart')}>重启</Button>
          <Button size="small" onClick={() => handleEdit(record)}>编辑</Button>
          <Popconfirm title="确认删除此网关?" onConfirm={() => handleDelete(record.gateway_name)}>
            <Button size="small" danger icon={<DeleteOutlined />}>删除</Button>
          </Popconfirm>
        </Space>
      ),
    },
  ];

  return (
    <div>
      <Card title="SIP 网关管理" extra={
        <Button type="primary" icon={<PlusOutlined />} onClick={handleAdd}>添加网关</Button>
      }>
        <Table columns={columns} dataSource={gateways} loading={loading} rowKey="gateway_name" />
      </Card>

      <Modal title={editingGateway ? '编辑网关' : '添加网关'} open={modalVisible} onOk={handleSave} onCancel={() => setModalVisible(false)}>
        <Form form={form} layout="vertical">
          <Form.Item name="gateway_name" label="网关名称" rules={[{ required: true }]}>
            <Input disabled={!!editingGateway} placeholder="trunk_provider" />
          </Form.Item>
          <Form.Item name="gateway_ip" label="IP地址" rules={[{ required: true }]}>
            <Input placeholder="192.168.1.100" />
          </Form.Item>
          <Form.Item name="gateway_port" label="端口" initialValue={9080}>
            <InputNumber min={1} max={65535} style={{ width: '100%' }} />
          </Form.Item>
          <Form.Item name="transport" label="传输协议" initialValue="udp">
            <Select>
              <Option value="udp">UDP</Option>
              <Option value="tcp">TCP</Option>
              <Option value="tls">TLS</Option>
            </Select>
          </Form.Item>
          <Form.Item name="register_flag" label="是否注册" valuePropName="checked" initialValue={true}>
            <Switch />
          </Form.Item>
        </Form>
      </Modal>
    </div>
  );
};

export default GatewayManagement;
