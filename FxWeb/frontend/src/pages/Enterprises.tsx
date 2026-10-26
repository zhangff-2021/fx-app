import React, { useEffect, useState } from 'react';
import { Table, Button, Modal, Form, Input, InputNumber, Tag, Space, message, Popconfirm, Select } from 'antd';
import { PlusOutlined, EditOutlined, DeleteOutlined, KeyOutlined } from '@ant-design/icons';
import { enterpriseApi } from '../services/api';

const Enterprises: React.FC = () => {
  const [data, setData] = useState<any[]>([]);
  const [loading, setLoading] = useState(false);
  const [modalOpen, setModalOpen] = useState(false);
  const [editingRecord, setEditingRecord] = useState<any>(null);
  const [form] = Form.useForm();
  const [submitting, setSubmitting] = useState(false);

  // Admin config modal
  const [adminModalOpen, setAdminModalOpen] = useState(false);
  const [adminForm] = Form.useForm();
  const [adminSubmitting, setAdminSubmitting] = useState(false);
  const [adminLoading, setAdminLoading] = useState(false);
  const [currentEid, setCurrentEid] = useState<number>(0);
  const [currentSeid, setCurrentSeid] = useState<number>(0);

  const user = JSON.parse(localStorage.getItem('user') || '{}');
  const isSuperAdmin = user.role === 'super_admin';

  const fetchData = async () => {
    setLoading(true);
    try {
      const res: any = await enterpriseApi.list(isSuperAdmin ? undefined : user.seid);
      setData(res.data?.records || []);
    } catch (err: any) {
      message.error(err.message);
    } finally {
      setLoading(false);
    }
  };

  useEffect(() => { fetchData(); }, []);

  const handleSubmit = async () => {
    try {
      const values = await form.validateFields();
      setSubmitting(true);
      if (editingRecord) {
        await enterpriseApi.update(editingRecord.id, values);
        message.success('更新成功');
      } else {
        await enterpriseApi.create({ ...values, seid: values.seid || user.seid });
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

  const handleDelete = async (eid: number) => {
    try {
      await enterpriseApi.delete(eid);
      message.success('删除成功');
      fetchData();
    } catch (err: any) {
      message.error(err.message);
    }
  };

  const openAdminModal = async (eid: number, seid: number) => {
    setCurrentEid(eid);
    setCurrentSeid(seid);
    setAdminModalOpen(true);
    setAdminLoading(true);
    try {
      const res: any = await enterpriseApi.getAdmin(eid, seid);
      const admin = res.data?.admin;
      if (admin) {
        adminForm.setFieldsValue({ number: admin.number, password: admin.password, name: admin.name });
      } else {
        adminForm.resetFields();
        adminForm.setFieldsValue({ name: '企业管理员' });
      }
    } catch (err: any) {
      message.error(err.message);
    } finally {
      setAdminLoading(false);
    }
  };

  const handleAdminSubmit = async () => {
    try {
      const values = await adminForm.validateFields();
      setAdminSubmitting(true);
      await enterpriseApi.setAdmin(currentEid, values, currentSeid);
      message.success('管理员账号配置成功');
      setAdminModalOpen(false);
      fetchData();
    } catch (err: any) {
      if (err.message) message.error(err.message);
    } finally {
      setAdminSubmitting(false);
    }
  };

  const columns = [
    { title: 'ID (eid)', dataIndex: 'id', key: 'id', width: 80 },
    { title: '超级企业', dataIndex: 'seid', key: 'seid', width: 80 },
    { title: '企业名称', dataIndex: 'name', key: 'name' },
    { title: '应用名称', dataIndex: 'app_name', key: 'app_name' },
    { title: 'App ID', dataIndex: 'app_id', key: 'app_id', width: 200 },
    {
      title: '状态', dataIndex: 'status', key: 'status', width: 80,
      render: (v: number) => (
        <Tag color={v === 1 ? 'green' : 'red'}>{v === 1 ? '启用' : '停用'}</Tag>
      ),
    },
    {
      title: '操作', key: 'action', width: 280,
      render: (_: unknown, record: any) => (
        <Space>
          <Button size="small" icon={<EditOutlined />} onClick={() => handleEdit(record)}>编辑</Button>
          {isSuperAdmin && (
            <>
              <Button size="small" icon={<KeyOutlined />} onClick={() => openAdminModal(record.id, record.seid)}>管理员</Button>
              <Popconfirm title="确定删除该企业？" onConfirm={() => handleDelete(record.id)}>
                <Button size="small" danger icon={<DeleteOutlined />}>删除</Button>
              </Popconfirm>
            </>
          )}
        </Space>
      ),
    },
  ];

  return (
    <div>
      <div style={{ marginBottom: 16, display: 'flex', justifyContent: 'space-between' }}>
        <h2 style={{ margin: 0 }}>企业管理</h2>
        {isSuperAdmin && (
          <Button type="primary" icon={<PlusOutlined />} onClick={() => {
            setEditingRecord(null);
            form.resetFields();
            setModalOpen(true);
          }}>
            新建企业
          </Button>
        )}
      </div>
      <Table columns={columns} dataSource={data} rowKey="id" loading={loading} scroll={{ x: 900 }} />

      {/* Create/Edit Enterprise Modal */}
      <Modal
        title={editingRecord ? '编辑企业' : '新建企业'}
        open={modalOpen}
        onCancel={() => { setModalOpen(false); setEditingRecord(null); }}
        onOk={handleSubmit}
        confirmLoading={submitting}
        width={560}
      >
        <Form form={form} layout="vertical">
          {!editingRecord && isSuperAdmin && (
            <Form.Item name="seid" label="超级企业ID" rules={[{ required: true }]}>
              <InputNumber style={{ width: '100%' }} min={1} />
            </Form.Item>
          )}
          <Form.Item name="name" label="企业名称" rules={[{ required: true }]}>
            <Input maxLength={63} />
          </Form.Item>
          <Form.Item name="app_name" label="应用名称" rules={[{ required: true }]}>
            <Input maxLength={63} />
          </Form.Item>
          <Form.Item name="app_id" label="App ID" rules={[{ required: true }]}>
            <Input maxLength={63} />
          </Form.Item>
          <Form.Item name="app_token" label="App Token" rules={[{ required: true }]}>
            <Input maxLength={63} />
          </Form.Item>
          {editingRecord && (
            <Form.Item name="status" label="状态">
              <Select options={[{ value: 1, label: '启用' }, { value: 0, label: '停用' }]} />
            </Form.Item>
          )}
        </Form>
      </Modal>

      {/* Admin Account Config Modal */}
      <Modal
        title="配置企业管理员账号"
        open={adminModalOpen}
        onCancel={() => setAdminModalOpen(false)}
        onOk={handleAdminSubmit}
        confirmLoading={adminSubmitting}
        loading={adminLoading}
        width={480}
      >
        <Form form={adminForm} layout="vertical">
          <Form.Item name="name" label="管理员姓名">
            <Input maxLength={127} placeholder="企业管理员" />
          </Form.Item>
          <Form.Item name="number" label="管理员账号" rules={[{ required: true, message: '请输入管理员账号' }]}>
            <Input maxLength={63} placeholder="登录时使用的账号" />
          </Form.Item>
          <Form.Item name="password" label="管理员密码" rules={[{ required: true, message: '请输入管理员密码' }]}>
            <Input.Password maxLength={63} placeholder="登录密码" />
          </Form.Item>
        </Form>
      </Modal>
    </div>
  );
};

export default Enterprises;
