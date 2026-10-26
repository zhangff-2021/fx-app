import React, { useEffect, useState } from 'react';
import {
  Table, Button, Modal, Form, Input, InputNumber, Tag, Space, message,
  Popconfirm, Select, Tabs, Badge,
} from 'antd';
import { PlusOutlined, EditOutlined, DeleteOutlined, ReloadOutlined } from '@ant-design/icons';
import { accountApi } from '../services/api';

const STATE_MAP: Record<number, { text: string; color: string }> = {
  0: { text: '离线', color: 'default' },
  1: { text: '空闲', color: 'green' },
  2: { text: '忙碌', color: 'orange' },
  3: { text: '忙碌(子)', color: 'orange' },
  4: { text: '休息', color: 'blue' },
  5: { text: '休息(子)', color: 'blue' },
  6: { text: '设备忙', color: 'purple' },
  7: { text: '设备忙(子)', color: 'purple' },
  8: { text: '通话中', color: 'red' },
  9: { text: '话后处理', color: 'gold' },
};

const ATTRIBUTE_MAP: Record<number, string> = { 0: '普通坐席', 1: '班长坐席', 2: '质检坐席' };
const MODE_MAP: Record<number, string> = { 0: 'SIP坐席', 1: 'API坐席', 2: '移动坐席' };

const Accounts: React.FC = () => {
  const [data, setData] = useState<any[]>([]);
  const [total, setTotal] = useState(0);
  const [page, setPage] = useState(1);
  const [loading, setLoading] = useState(false);
  const [modalOpen, setModalOpen] = useState(false);
  const [editingRecord, setEditingRecord] = useState<any>(null);
  const [form] = Form.useForm();
  const [submitting, setSubmitting] = useState(false);
  const [states, setStates] = useState<any[]>([]);
  const [eidFilter, setEidFilter] = useState<number | undefined>();

  const user = JSON.parse(localStorage.getItem('user') || '{}');
  const canEdit = user.role === 'super_admin' || user.role === 'enterprise_admin';

  const fetchData = async (p = page) => {
    setLoading(true);
    try {
      const res: any = await accountApi.list({ eid: eidFilter, page: p, page_size: 20 });
      setData(res.data?.records || []);
      setTotal(res.data?.total || 0);
    } catch (err: any) {
      message.error(err.message);
    } finally {
      setLoading(false);
    }
  };

  const fetchStates = async () => {
    try {
      const res: any = await accountApi.getStates(eidFilter);
      setStates(res.data?.records || []);
    } catch { /* ignore */ }
  };

  useEffect(() => { fetchData(); }, [page, eidFilter]);

  const handleSubmit = async () => {
    try {
      const values = await form.validateFields();
      setSubmitting(true);
      const eid = editingRecord ? editingRecord.eid : (values.eid || user.eid);
      if (editingRecord) {
        const { eid: _eid, ...rest } = values;
        await accountApi.update(editingRecord.id, rest);
        message.success('更新成功');
      } else {
        await accountApi.create(eid, values);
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
    form.setFieldsValue({ ...record, eid: record.eid });
    setModalOpen(true);
  };

  const handleDelete = async (uid: number) => {
    try {
      await accountApi.delete(uid);
      message.success('删除成功');
      fetchData();
    } catch (err: any) {
      message.error(err.message);
    }
  };

  const columns = [
    { title: 'ID', dataIndex: 'id', key: 'id', width: 60 },
    { title: '企业(eid)', dataIndex: 'eid', key: 'eid', width: 80 },
    { title: '姓名', dataIndex: 'name', key: 'name' },
    { title: '分机号', dataIndex: 'number', key: 'number', width: 120 },
    { title: '工号', dataIndex: 'work_number', key: 'work_number', width: 100 },
    {
      title: '类型', dataIndex: 'attribute', key: 'attribute', width: 100,
      render: (v: number) => ATTRIBUTE_MAP[v] || v,
    },
    {
      title: '模式', dataIndex: 'mode', key: 'mode', width: 90,
      render: (v: number) => MODE_MAP[v] || v,
    },
    {
      title: '状态', dataIndex: 'disabled', key: 'disabled', width: 80,
      render: (v: number) => (
        <Tag color={v === 0 ? 'green' : 'red'}>{v === 0 ? '启用' : '禁用'}</Tag>
      ),
    },
    {
      title: '操作', key: 'action', width: 180,
      render: (_: unknown, record: any) => (
        canEdit ? (
          <Space>
            <Button size="small" icon={<EditOutlined />} onClick={() => handleEdit(record)}>编辑</Button>
            <Popconfirm title="确定删除该坐席？" onConfirm={() => handleDelete(record.id)}>
              <Button size="small" danger icon={<DeleteOutlined />}>删除</Button>
            </Popconfirm>
          </Space>
        ) : <Tag>只读</Tag>
      ),
    },
  ];

  const stateColumns = [
    { title: '坐席', dataIndex: 'account_name', key: 'account_name' },
    { title: '分机号', dataIndex: 'account_number', key: 'account_number', width: 120 },
    {
      title: '状态', dataIndex: 'state', key: 'state', width: 120,
      render: (v: number) => {
        const s = STATE_MAP[v] || { text: `状态${v}`, color: 'default' };
        return <Badge color={s.color} text={s.text} />;
      },
    },
    {
      title: '注册', dataIndex: 'regs_state', key: 'regs_state', width: 80,
      render: (v: number) => (
        <Tag color={v === 1 ? 'green' : 'default'}>{v === 1 ? '在线' : '离线'}</Tag>
      ),
    },
  ];

  return (
    <div>
      <div style={{ marginBottom: 16, display: 'flex', justifyContent: 'space-between', alignItems: 'center' }}>
        <h2 style={{ margin: 0 }}>坐席管理</h2>
        <Space>
          {user.role === 'super_admin' && (
            <InputNumber
              placeholder="筛选企业ID"
              min={0}
              value={eidFilter}
              onChange={(v) => { setEidFilter(v || undefined); setPage(1); }}
              style={{ width: 140 }}
            />
          )}
          {canEdit && (
            <Button type="primary" icon={<PlusOutlined />} onClick={() => {
              setEditingRecord(null);
              form.resetFields();
              setModalOpen(true);
            }}>
              新建坐席
            </Button>
          )}
        </Space>
      </div>
      <Tabs
        items={[
          {
            key: 'list',
            label: '坐席列表',
            children: (
              <Table
                columns={columns} dataSource={data} rowKey="id" loading={loading}
                scroll={{ x: 900 }}
                pagination={{
                  current: page, total, pageSize: 20,
                  onChange: (p) => setPage(p),
                  showTotal: (t) => `共 ${t} 条`,
                }}
              />
            ),
          },
          {
            key: 'states',
            label: '实时状态',
            children: (
              <>
                <Button
                  icon={<ReloadOutlined />}
                  onClick={fetchStates}
                  style={{ marginBottom: 12 }}
                >
                  刷新状态
                </Button>
                <Table columns={stateColumns} dataSource={states} rowKey="uid" />
              </>
            ),
          },
        ]}
      />
      <Modal
        title={editingRecord ? '编辑坐席' : '新建坐席'}
        open={modalOpen}
        onCancel={() => { setModalOpen(false); setEditingRecord(null); }}
        onOk={handleSubmit}
        confirmLoading={submitting}
        width={560}
      >
        <Form form={form} layout="vertical">
          {!editingRecord && (
            <Form.Item name="eid" label="企业ID (eid)" rules={[{ required: true }]}>
              <InputNumber style={{ width: '100%' }} min={1} defaultValue={user.eid} />
            </Form.Item>
          )}
          <Form.Item name="name" label="姓名" rules={[{ required: true }]}>
            <Input maxLength={127} />
          </Form.Item>
          <Form.Item name="number" label="分机号" rules={[{ required: true }]}>
            <Input maxLength={63} disabled={!!editingRecord} />
          </Form.Item>
          <Form.Item name="password" label={editingRecord ? '新密码(留空不修改)' : '密码'} rules={editingRecord ? [] : [{ required: true }]}>
            <Input.Password maxLength={63} />
          </Form.Item>
          <Form.Item name="work_number" label="工号">
            <Input maxLength={63} />
          </Form.Item>
          <Space style={{ width: '100%' }} size="large">
            <Form.Item name="attribute" label="坐席类型" initialValue={0}>
              <Select style={{ width: 140 }} options={[
                { value: 0, label: '普通坐席' },
                { value: 1, label: '班长坐席' },
                { value: 2, label: '质检坐席' },
              ]} />
            </Form.Item>
            <Form.Item name="mode" label="坐席模式" initialValue={0}>
              <Select style={{ width: 140 }} options={[
                { value: 0, label: 'SIP坐席' },
                { value: 1, label: 'API坐席' },
                { value: 2, label: '移动坐席' },
              ]} />
            </Form.Item>
          </Space>
          {editingRecord && (
            <Form.Item name="disabled" label="状态">
              <Select options={[{ value: 0, label: '启用' }, { value: 1, label: '禁用' }]} />
            </Form.Item>
          )}
        </Form>
      </Modal>
    </div>
  );
};

export default Accounts;
