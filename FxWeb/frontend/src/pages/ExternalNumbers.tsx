import React, { useEffect, useState } from 'react';
import {
  Table, Button, Modal, Form, Input, InputNumber, Tag, Space, message, Popconfirm,
  Select, Tabs, Switch, Row, Col,
} from 'antd';
import { PlusOutlined, EditOutlined, DeleteOutlined } from '@ant-design/icons';
import { externalNumberApi, enterpriseApi } from '../services/api';

const MODE_TYPE_MAP: Record<number, string> = { 1: '注册模式', 2: 'SIP中继', 3: '接收注册' };
const DTMF_TYPE_MAP: Record<number, string> = { 0: 'RFC2833', 1: 'Inband' };
const LINE_TYPE_MAP: Record<number, string> = { 0: '总机', 1: '直线', 2: '会议' };
const PERMISSION_MAP: Record<number, string> = { 0: '无', 1: '国内', 2: '本地', 3: '国际' };
const ATTRIBUTE_MAP: Record<number, string> = { 0: '普通', 1: '中继专用', 2: '坐席专用' };
const STATUS_MAP: Record<number, { text: string; color: string }> = {
  0: { text: '正常', color: 'green' },
  1: { text: '暂停', color: 'orange' },
  2: { text: '寻呼', color: 'blue' },
  3: { text: '用户暂停', color: 'default' },
};

const ExternalNumbers: React.FC = () => {
  const [data, setData] = useState<any[]>([]);
  const [loading, setLoading] = useState(false);
  const [total, setTotal] = useState(0);
  const [page, setPage] = useState(1);
  const [pageSize, setPageSize] = useState(20);
  const [modalOpen, setModalOpen] = useState(false);
  const [editingRecord, setEditingRecord] = useState<any>(null);
  const [form] = Form.useForm();
  const [submitting, setSubmitting] = useState(false);
  const [enterprises, setEnterprises] = useState<any[]>([]);

  const user = JSON.parse(localStorage.getItem('user') || '{}');
  const isSuperAdmin = user.role === 'super_admin';
  const currentEid = isSuperAdmin ? undefined : user.eid;

  const fetchEnterprises = async () => {
    try {
      const res: any = await enterpriseApi.list(user.seid);
      setEnterprises(res.data?.records || []);
    } catch { /* ignore */ }
  };

  const fetchData = async () => {
    setLoading(true);
    try {
      const res: any = await externalNumberApi.list({
        eid: currentEid, page, page_size: pageSize,
      });
      setData(res.data?.records || []);
      setTotal(res.data?.total || 0);
    } catch (err: any) {
      message.error(err.message);
    } finally {
      setLoading(false);
    }
  };

  useEffect(() => { fetchEnterprises(); }, []);
  useEffect(() => { fetchData(); }, [page, pageSize]);

  const handleSubmit = async () => {
    try {
      const values = await form.validateFields();
      setSubmitting(true);
      // Convert switch booleans to 0/1
      const boolFields = ['register', 'caller_id_in_from', 'extension_in_contact', 'is_allow_outcall', 'disabled'];
      boolFields.forEach((f) => {
        if (values[f] !== undefined) values[f] = values[f] ? 1 : 0;
      });
      if (editingRecord) {
        await externalNumberApi.update(editingRecord.id, values);
        message.success('更新成功');
      } else {
        await externalNumberApi.create({ ...values, eid: values.eid || user.eid });
        message.success('创建成功');
      }
      setModalOpen(false);
      form.resetFields();
      setEditingRecord(null);
      fetchData();
    } catch (err: any) {
      if (err.message) message.error(err.message);
    } finally {
      setSubmitting(false);
    }
  };

  const handleEdit = (record: any) => {
    setEditingRecord(record);
    const formData = { ...record };
    // Convert 0/1 to boolean for switches
    const boolFields = ['register', 'caller_id_in_from', 'extension_in_contact', 'is_allow_outcall', 'disabled'];
    boolFields.forEach((f) => {
      if (formData[f] !== undefined) formData[f] = formData[f] === 1;
    });
    form.setFieldsValue(formData);
    setModalOpen(true);
  };

  const handleDelete = async (id: number) => {
    try {
      await externalNumberApi.delete(id);
      message.success('删除成功');
      fetchData();
    } catch (err: any) {
      message.error(err.message);
    }
  };

  const openCreate = () => {
    setEditingRecord(null);
    form.resetFields();
    form.setFieldsValue({
      mode_type: 1, dtmf_type: 1, type: 0, call_permission: 2,
      max_incall: 99, max_outcall: 99, max_call: 99,
      expire_seconds: 900, retry_seconds: 60, register: false,
      is_allow_outcall: true, disabled: false,
      caller_id_in_from: false, extension_in_contact: false,
    });
    setModalOpen(true);
  };

  const columns = [
    { title: 'ID', dataIndex: 'id', key: 'id', width: 60 },
    { title: 'seid', dataIndex: 'seid', key: 'seid', width: 60 },
    { title: 'eid', dataIndex: 'eid', key: 'eid', width: 60 },
    { title: '外线名称', dataIndex: 'pub_name', key: 'pub_name', width: 120 },
    { title: '外线号码', dataIndex: 'pub_number', key: 'pub_number', width: 130 },
    { title: '城市', dataIndex: 'city', key: 'city', width: 80 },
    {
      title: '模式', dataIndex: 'mode_type', key: 'mode_type', width: 100,
      render: (v: number) => MODE_TYPE_MAP[v] || v,
    },
    {
      title: '类型', dataIndex: 'type', key: 'type', width: 70,
      render: (v: number) => LINE_TYPE_MAP[v] || v,
    },
    {
      title: '权限', dataIndex: 'call_permission', key: 'call_permission', width: 70,
      render: (v: number) => PERMISSION_MAP[v] || v,
    },
    {
      title: '注册', dataIndex: 'register', key: 'register', width: 60,
      render: (v: number) => <Tag color={v === 1 ? 'blue' : 'default'}>{v === 1 ? '是' : '否'}</Tag>,
    },
    {
      title: '状态', dataIndex: 'status', key: 'status', width: 90,
      render: (v: number) => {
        const s = STATUS_MAP[v] || { text: v, color: 'default' };
        return <Tag color={s.color}>{s.text}</Tag>;
      },
    },
    {
      title: '启用', dataIndex: 'disabled', key: 'disabled', width: 60,
      render: (v: number) => <Tag color={v === 0 ? 'green' : 'red'}>{v === 0 ? '是' : '否'}</Tag>,
    },
    {
      title: '操作', key: 'action', width: 150, fixed: 'right' as const,
      render: (_: unknown, record: any) => (
        <Space>
          <Button size="small" icon={<EditOutlined />} onClick={() => handleEdit(record)}>编辑</Button>
          <Popconfirm title="确定删除该外线？" onConfirm={() => handleDelete(record.id)}>
            <Button size="small" danger icon={<DeleteOutlined />}>删除</Button>
          </Popconfirm>
        </Space>
      ),
    },
  ];

  const basicTab = (
    <>
      {!editingRecord && (
        <Form.Item name="eid" label="所属企业" rules={[{ required: true, message: '请选择企业' }]}>
          <Select
            placeholder="选择企业"
            options={enterprises.map((e: any) => ({ value: e.id, label: `${e.name} (eid:${e.id})` }))}
          />
        </Form.Item>
      )}
      <Row gutter={16}>
        <Col span={12}>
          <Form.Item name="pub_name" label="外线名称" rules={[{ required: true, message: '请输入外线名称' }]}>
            <Input maxLength={63} />
          </Form.Item>
        </Col>
        <Col span={12}>
          <Form.Item name="pub_number" label="外线号码" rules={[{ required: true, message: '请输入外线号码' }]}>
            <Input maxLength={63} />
          </Form.Item>
        </Col>
      </Row>
      <Row gutter={16}>
        <Col span={12}>
          <Form.Item name="area_code" label="区号">
            <Input maxLength={63} />
          </Form.Item>
        </Col>
        <Col span={12}>
          <Form.Item name="city" label="城市">
            <Input maxLength={63} />
          </Form.Item>
        </Col>
      </Row>
    </>
  );

  const sipTab = (
    <>
      <Row gutter={16}>
        <Col span={12}>
          <Form.Item name="username" label="认证用户">
            <Input maxLength={255} />
          </Form.Item>
        </Col>
        <Col span={12}>
          <Form.Item name="password" label="密码">
            <Input.Password maxLength={255} />
          </Form.Item>
        </Col>
      </Row>
      <Row gutter={16}>
        <Col span={12}>
          <Form.Item name="realm" label="Realm">
            <Input maxLength={255} placeholder="*" />
          </Form.Item>
        </Col>
        <Col span={12}>
          <Form.Item name="proxy" label="Proxy">
            <Input maxLength={255} />
          </Form.Item>
        </Col>
      </Row>
      <Row gutter={16}>
        <Col span={12}>
          <Form.Item name="from_user" label="From User">
            <Input maxLength={255} />
          </Form.Item>
        </Col>
        <Col span={12}>
          <Form.Item name="from_domain" label="From Domain">
            <Input maxLength={255} />
          </Form.Item>
        </Col>
      </Row>
      <Row gutter={16}>
        <Col span={12}>
          <Form.Item name="extension" label="Extension">
            <Input maxLength={255} />
          </Form.Item>
        </Col>
        <Col span={12}>
          <Form.Item name="register_proxy" label="Register Proxy">
            <Input maxLength={255} />
          </Form.Item>
        </Col>
      </Row>
      <Row gutter={16}>
        <Col span={8}>
          <Form.Item name="register" label="注册" valuePropName="checked">
            <Switch />
          </Form.Item>
        </Col>
        <Col span={8}>
          <Form.Item name="register_transport" label="传输协议">
            <Select allowClear options={[
              { value: 'udp', label: 'UDP' }, { value: 'tcp', label: 'TCP' }, { value: 'tls', label: 'TLS' },
            ]} />
          </Form.Item>
        </Col>
        <Col span={8}>
          <Form.Item name="expire_seconds" label="过期时间(秒)">
            <InputNumber min={1} style={{ width: '100%' }} />
          </Form.Item>
        </Col>
      </Row>
      <Row gutter={16}>
        <Col span={8}>
          <Form.Item name="retry_seconds" label="重试间隔(秒)">
            <InputNumber min={1} style={{ width: '100%' }} />
          </Form.Item>
        </Col>
        <Col span={8}>
          <Form.Item name="ping" label="Ping间隔(秒)">
            <InputNumber min={0} style={{ width: '100%' }} />
          </Form.Item>
        </Col>
        <Col span={8}>
          <Form.Item name="contact_params" label="Contact参数">
            <Input maxLength={255} />
          </Form.Item>
        </Col>
      </Row>
    </>
  );

  const callTab = (
    <>
      <Row gutter={16}>
        <Col span={8}>
          <Form.Item name="mode_type" label="模式类型">
            <Select options={Object.entries(MODE_TYPE_MAP).map(([k, v]) => ({ value: Number(k), label: v }))} />
          </Form.Item>
        </Col>
        <Col span={8}>
          <Form.Item name="dtmf_type" label="收号方式">
            <Select options={Object.entries(DTMF_TYPE_MAP).map(([k, v]) => ({ value: Number(k), label: v }))} />
          </Form.Item>
        </Col>
        <Col span={8}>
          <Form.Item name="type" label="线路类型">
            <Select options={Object.entries(LINE_TYPE_MAP).map(([k, v]) => ({ value: Number(k), label: v }))} />
          </Form.Item>
        </Col>
      </Row>
      <Row gutter={16}>
        <Col span={8}>
          <Form.Item name="call_permission" label="呼叫权限">
            <Select options={Object.entries(PERMISSION_MAP).map(([k, v]) => ({ value: Number(k), label: v }))} />
          </Form.Item>
        </Col>
        <Col span={8}>
          <Form.Item name="attribute" label="属性">
            <Select options={Object.entries(ATTRIBUTE_MAP).map(([k, v]) => ({ value: Number(k), label: v }))} />
          </Form.Item>
        </Col>
        <Col span={8}>
          <Form.Item name="status" label="线路状态">
            <Select options={Object.entries(STATUS_MAP).map(([k, v]) => ({ value: Number(k), label: v.text }))} />
          </Form.Item>
        </Col>
      </Row>
      <Row gutter={16}>
        <Col span={8}>
          <Form.Item name="max_incall" label="最大呼入并发">
            <InputNumber min={0} style={{ width: '100%' }} />
          </Form.Item>
        </Col>
        <Col span={8}>
          <Form.Item name="max_outcall" label="最大呼出并发">
            <InputNumber min={0} style={{ width: '100%' }} />
          </Form.Item>
        </Col>
        <Col span={8}>
          <Form.Item name="max_call" label="最大并发">
            <InputNumber min={0} style={{ width: '100%' }} />
          </Form.Item>
        </Col>
      </Row>
      <Row gutter={16}>
        <Col span={6}>
          <Form.Item name="is_allow_outcall" label="允许呼出" valuePropName="checked">
            <Switch />
          </Form.Item>
        </Col>
        <Col span={6}>
          <Form.Item name="disabled" label="禁用" valuePropName="checked">
            <Switch />
          </Form.Item>
        </Col>
        <Col span={6}>
          <Form.Item name="caller_id_in_from" label="CallerID in From" valuePropName="checked">
            <Switch />
          </Form.Item>
        </Col>
        <Col span={6}>
          <Form.Item name="extension_in_contact" label="Extension in Contact" valuePropName="checked">
            <Switch />
          </Form.Item>
        </Col>
      </Row>
    </>
  );

  const advancedTab = (
    <>
      <Row gutter={16}>
        <Col span={8}>
          <Form.Item name="ivr_flow_id" label="IVR流程ID">
            <InputNumber min={0} style={{ width: '100%' }} />
          </Form.Item>
        </Col>
        <Col span={8}>
          <Form.Item name="change_flag" label="可改号">
            <Select options={[{ value: 0, label: '否' }, { value: 1, label: '是' }]} />
          </Form.Item>
        </Col>
      </Row>
      <h4 style={{ margin: '16px 0 8px' }}>呼叫频次限制</h4>
      <Row gutter={16}>
        <Col span={12}>
          <Form.Item name="restrict_number" label="限制次数">
            <InputNumber min={0} style={{ width: '100%' }} />
          </Form.Item>
        </Col>
        <Col span={12}>
          <Form.Item name="restrict_time" label="限制时间(秒)">
            <InputNumber min={0} style={{ width: '100%' }} />
          </Form.Item>
        </Col>
      </Row>
      <Row gutter={16}>
        <Col span={12}>
          <Form.Item name="restrict_realnumber" label="实时限制次数">
            <InputNumber min={0} style={{ width: '100%' }} />
          </Form.Item>
        </Col>
        <Col span={12}>
          <Form.Item name="restrict_realtime" label="实时限制时间(秒)">
            <InputNumber min={0} style={{ width: '100%' }} />
          </Form.Item>
        </Col>
      </Row>
    </>
  );

  const tabItems = [
    { key: 'basic', label: '基本信息', children: basicTab },
    { key: 'sip', label: 'SIP配置', children: sipTab },
    { key: 'call', label: '呼叫设置', children: callTab },
    { key: 'advanced', label: '高级设置', children: advancedTab },
  ];

  return (
    <div>
      <div style={{ marginBottom: 16, display: 'flex', justifyContent: 'space-between' }}>
        <h2 style={{ margin: 0 }}>外线管理</h2>
        <Button type="primary" icon={<PlusOutlined />} onClick={openCreate}>
          新建外线
        </Button>
      </div>
      <Table
        columns={columns}
        dataSource={data}
        rowKey="id"
        loading={loading}
        scroll={{ x: 1300 }}
        pagination={{
          current: page, pageSize, total,
          showSizeChanger: true, showTotal: (t) => `共 ${t} 条`,
          onChange: (p, ps) => { setPage(p); setPageSize(ps); },
        }}
      />
      <Modal
        title={editingRecord ? '编辑外线' : '新建外线'}
        open={modalOpen}
        onCancel={() => { setModalOpen(false); setEditingRecord(null); }}
        onOk={handleSubmit}
        confirmLoading={submitting}
        width={720}
        destroyOnClose
      >
        <Form form={form} layout="vertical">
          <Tabs items={tabItems} defaultActiveKey="basic" />
        </Form>
      </Modal>
    </div>
  );
};

export default ExternalNumbers;
