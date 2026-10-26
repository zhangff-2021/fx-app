import React, { useEffect, useState } from 'react';
import { Table, Button, Modal, Form, Input, Tag, Space, message, Popconfirm } from 'antd';
import { PlusOutlined, EditOutlined } from '@ant-design/icons';
import { superEnterpriseApi } from '../services/api';

const SuperEnterprises: React.FC = () => {
  const [data, setData] = useState<any[]>([]);
  const [loading, setLoading] = useState(false);
  const [modalOpen, setModalOpen] = useState(false);
  const [editingRecord, setEditingRecord] = useState<any>(null);
  const [form] = Form.useForm();
  const [submitting, setSubmitting] = useState(false);

  const user = JSON.parse(localStorage.getItem('user') || '{}');
  const isSuperAdmin = user.role === 'super_admin';

  const fetchData = async () => {
    setLoading(true);
    try {
      const res: any = await superEnterpriseApi.list();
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
        await superEnterpriseApi.update(editingRecord.id, values);
        message.success('更新成功');
      } else {
        await superEnterpriseApi.create(values);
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
    form.setFieldsValue({ name: record.name });
    setModalOpen(true);
  };

  const handleToggleStatus = async (record: any) => {
    try {
      await superEnterpriseApi.update(record.id, { status: record.status === 1 ? 0 : 1 });
      message.success(record.status === 1 ? '已停用' : '已启用');
      fetchData();
    } catch (err: any) {
      message.error(err.message);
    }
  };

  const columns = [
    { title: 'ID (seid)', dataIndex: 'id', key: 'id', width: 100 },
    { title: '名称', dataIndex: 'name', key: 'name' },
    { title: '下属企业数', dataIndex: 'enterprise_count', key: 'enterprise_count', width: 120 },
    {
      title: '状态', dataIndex: 'status', key: 'status', width: 100,
      render: (v: number) => (
        <Tag color={v === 1 ? 'green' : 'red'}>{v === 1 ? '启用' : '停用'}</Tag>
      ),
    },
    {
      title: '操作', key: 'action', width: 200,
      render: (_: unknown, record: any) => (
        <Space>
          <Button size="small" icon={<EditOutlined />} onClick={() => handleEdit(record)}>
            编辑
          </Button>
          {isSuperAdmin && (
            <Popconfirm
              title={record.status === 1 ? '确定停用？' : '确定启用？'}
              onConfirm={() => handleToggleStatus(record)}
            >
              <Button size="small" danger={record.status === 1}>
                {record.status === 1 ? '停用' : '启用'}
              </Button>
            </Popconfirm>
          )}
        </Space>
      ),
    },
  ];

  return (
    <div>
      <div style={{ marginBottom: 16, display: 'flex', justifyContent: 'space-between' }}>
        <h2 style={{ margin: 0 }}>超级企业管理</h2>
        {isSuperAdmin && (
          <Button type="primary" icon={<PlusOutlined />} onClick={() => {
            setEditingRecord(null);
            form.resetFields();
            setModalOpen(true);
          }}>
            新建超级企业
          </Button>
        )}
      </div>
      <Table columns={columns} dataSource={data} rowKey="id" loading={loading} />
      <Modal
        title={editingRecord ? '编辑超级企业' : '新建超级企业'}
        open={modalOpen}
        onCancel={() => { setModalOpen(false); setEditingRecord(null); }}
        onOk={handleSubmit}
        confirmLoading={submitting}
      >
        <Form form={form} layout="vertical">
          <Form.Item name="name" label="企业名称" rules={[{ required: true, message: '请输入名称' }]}>
            <Input placeholder="输入超级企业名称" maxLength={63} />
          </Form.Item>
        </Form>
      </Modal>
    </div>
  );
};

export default SuperEnterprises;
