import React, { useEffect, useState } from 'react';
import {
  Table, Button, Modal, Form, Input, InputNumber, Tag, Space, message,
  Popconfirm, Select, Drawer,
} from 'antd';
import { PlusOutlined, EditOutlined, DeleteOutlined, TeamOutlined } from '@ant-design/icons';
import { groupApi } from '../services/api';

const SEAT_POLICY_MAP: Record<number, string> = {
  0: '最长空闲', 1: '随机选择', 2: '轮询选择',
};

const Groups: React.FC = () => {
  const [data, setData] = useState<any[]>([]);
  const [loading, setLoading] = useState(false);
  const [modalOpen, setModalOpen] = useState(false);
  const [editingRecord, setEditingRecord] = useState<any>(null);
  const [form] = Form.useForm();
  const [submitting, setSubmitting] = useState(false);
  const [memberDrawer, setMemberDrawer] = useState(false);
  const [currentGroup, setCurrentGroup] = useState<any>(null);
  const [members, setMembers] = useState<any[]>([]);
  const [addMemberForm] = Form.useForm();
  const [eidFilter, setEidFilter] = useState<number | undefined>();

  const user = JSON.parse(localStorage.getItem('user') || '{}');
  const canEdit = user.role === 'super_admin' || user.role === 'enterprise_admin';

  const fetchData = async () => {
    setLoading(true);
    try {
      const res: any = await groupApi.list(eidFilter);
      setData(res.data?.records || []);
    } catch (err: any) {
      message.error(err.message);
    } finally {
      setLoading(false);
    }
  };

  useEffect(() => { fetchData(); }, [eidFilter]);

  const handleSubmit = async () => {
    try {
      const values = await form.validateFields();
      setSubmitting(true);
      const eid = editingRecord ? editingRecord.eid : (values.eid || user.eid);
      if (editingRecord) {
        const { eid: _eid, ...rest } = values;
        await groupApi.update(editingRecord.id, rest);
        message.success('更新成功');
      } else {
        await groupApi.create(eid, values);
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
    form.setFieldsValue(record);
    setModalOpen(true);
  };

  const handleDelete = async (gid: number) => {
    try {
      await groupApi.delete(gid);
      message.success('删除成功');
      fetchData();
    } catch (err: any) {
      message.error(err.message);
    }
  };

  const openMembers = async (record: any) => {
    setCurrentGroup(record);
    setMemberDrawer(true);
    try {
      const res: any = await groupApi.getMembers(record.id);
      setMembers(res.data?.members || []);
    } catch (err: any) {
      message.error(err.message);
    }
  };

  const handleAddMember = async () => {
    try {
      const values = await addMemberForm.validateFields();
      await groupApi.addMember(currentGroup.id, currentGroup.eid, values);
      message.success('添加成功');
      addMemberForm.resetFields();
      const res: any = await groupApi.getMembers(currentGroup.id);
      setMembers(res.data?.members || []);
      fetchData();
    } catch (err: any) {
      if (err.message) message.error(err.message);
    }
  };

  const handleRemoveMember = async (uid: number) => {
    try {
      await groupApi.removeMember(currentGroup.id, uid);
      message.success('已移除');
      const res: any = await groupApi.getMembers(currentGroup.id);
      setMembers(res.data?.members || []);
      fetchData();
    } catch (err: any) {
      message.error(err.message);
    }
  };

  const ROLE_MAP: Record<number, string> = { 0: '普通', 1: '群主', 2: '管理员' };

  const columns = [
    { title: 'ID (gid)', dataIndex: 'id', key: 'id', width: 80 },
    { title: '企业(eid)', dataIndex: 'eid', key: 'eid', width: 80 },
    { title: '群组名称', dataIndex: 'name', key: 'name' },
    { title: '父级', dataIndex: 'parent_id', key: 'parent_id', width: 80,
      render: (v: number) => v === 0 ? '-' : v },
    { title: '层级', dataIndex: 'level', key: 'level', width: 60 },
    { title: '坐席策略', dataIndex: 'seat_policy', key: 'seat_policy', width: 100,
      render: (v: number) => SEAT_POLICY_MAP[v] || v },
    { title: '成员数', dataIndex: 'member_count', key: 'member_count', width: 80 },
    {
      title: '操作', key: 'action', width: 260,
      render: (_: unknown, record: any) => (
        <Space>
          <Button size="small" icon={<TeamOutlined />} onClick={() => openMembers(record)}>成员</Button>
          {canEdit && (
            <>
              <Button size="small" icon={<EditOutlined />} onClick={() => handleEdit(record)}>编辑</Button>
              <Popconfirm title="删除群组将同时移除所有成员关联" onConfirm={() => handleDelete(record.id)}>
                <Button size="small" danger icon={<DeleteOutlined />}>删除</Button>
              </Popconfirm>
            </>
          )}
        </Space>
      ),
    },
  ];

  const memberColumns = [
    { title: '坐席ID', dataIndex: 'uid', key: 'uid', width: 80 },
    { title: '姓名', dataIndex: 'account_name', key: 'account_name' },
    { title: '分机号', dataIndex: 'account_number', key: 'account_number', width: 120 },
    { title: '角色', dataIndex: 'role', key: 'role', width: 80,
      render: (v: number) => <Tag>{ROLE_MAP[v] || v}</Tag> },
    {
      title: '操作', key: 'action', width: 80,
      render: (_: unknown, record: any) => canEdit ? (
        <Popconfirm title="确定移除？" onConfirm={() => handleRemoveMember(record.uid)}>
          <Button size="small" danger>移除</Button>
        </Popconfirm>
      ) : null,
    },
  ];

  return (
    <div>
      <div style={{ marginBottom: 16, display: 'flex', justifyContent: 'space-between', alignItems: 'center' }}>
        <h2 style={{ margin: 0 }}>群组/技能组管理</h2>
        <Space>
          {user.role === 'super_admin' && (
            <InputNumber
              placeholder="筛选企业ID"
              min={0}
              value={eidFilter}
              onChange={(v) => setEidFilter(v || undefined)}
              style={{ width: 140 }}
            />
          )}
          {canEdit && (
            <Button type="primary" icon={<PlusOutlined />} onClick={() => {
              setEditingRecord(null);
              form.resetFields();
              setModalOpen(true);
            }}>
              新建群组
            </Button>
          )}
        </Space>
      </div>
      <Table columns={columns} dataSource={data} rowKey="id" loading={loading} scroll={{ x: 900 }} />

      <Modal
        title={editingRecord ? '编辑群组' : '新建群组'}
        open={modalOpen}
        onCancel={() => { setModalOpen(false); setEditingRecord(null); }}
        onOk={handleSubmit}
        confirmLoading={submitting}
        width={520}
      >
        <Form form={form} layout="vertical">
          {!editingRecord && (
            <Form.Item name="eid" label="企业ID (eid)" rules={[{ required: true }]}>
              <InputNumber style={{ width: '100%' }} min={1} defaultValue={user.eid} />
            </Form.Item>
          )}
          <Form.Item name="name" label="群组名称" rules={[{ required: true }]}>
            <Input maxLength={50} />
          </Form.Item>
          <Form.Item name="parent_id" label="父群组ID" initialValue={0}>
            <InputNumber style={{ width: '100%' }} min={0} />
          </Form.Item>
          <Space style={{ width: '100%' }} size="large">
            <Form.Item name="seat_policy" label="坐席选择策略" initialValue={0}>
              <Select style={{ width: 160 }} options={[
                { value: 0, label: '最长空闲' },
                { value: 1, label: '随机选择' },
                { value: 2, label: '轮询选择' },
              ]} />
            </Form.Item>
            <Form.Item name="group_type" label="群组类型" initialValue={0}>
              <Select style={{ width: 160 }} options={[
                { value: 0, label: '普通群组' },
              ]} />
            </Form.Item>
          </Space>
        </Form>
      </Modal>

      <Drawer
        title={`成员管理 - ${currentGroup?.name || ''}`}
        open={memberDrawer}
        onClose={() => { setMemberDrawer(false); setCurrentGroup(null); }}
        width={600}
      >
        {canEdit && (
          <Form form={addMemberForm} layout="inline" style={{ marginBottom: 16 }}>
            <Form.Item name="uid" rules={[{ required: true, message: '坐席ID' }]}>
              <InputNumber placeholder="坐席ID (uid)" min={1} />
            </Form.Item>
            <Form.Item name="role" initialValue={0}>
              <Select style={{ width: 120 }} options={[
                { value: 0, label: '普通' },
                { value: 1, label: '群主' },
                { value: 2, label: '管理员' },
              ]} />
            </Form.Item>
            <Form.Item>
              <Button type="primary" onClick={handleAddMember}>添加</Button>
            </Form.Item>
          </Form>
        )}
        <Table columns={memberColumns} dataSource={members} rowKey="uid" pagination={false} />
      </Drawer>
    </div>
  );
};

export default Groups;
