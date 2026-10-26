import React, { useEffect, useState } from 'react';
import { Card, Table, Button, Modal, Form, Input, message, Popconfirm, Space, Tag } from 'antd';
import { PlusOutlined, DeleteOutlined, EditOutlined, EyeOutlined } from '@ant-design/icons';
import { ivrApi } from '../services/api';

const { TextArea } = Input;

const IVRManagement: React.FC = () => {
  const [files, setFiles] = useState<any[]>([]);
  const [loading, setLoading] = useState(false);
  const [viewModal, setViewModal] = useState(false);
  const [createModal, setCreateModal] = useState(false);
  const [editModal, setEditModal] = useState(false);
  const [currentFile, setCurrentFile] = useState<any>(null);
  const [fileContent, setFileContent] = useState<string>('');
  const [editForm] = Form.useForm();
  const [createForm] = Form.useForm();

  useEffect(() => {
    loadFiles();
  }, []);

  const loadFiles = async () => {
    setLoading(true);
    try {
      const res: any = await ivrApi.list();
      setFiles(res.data?.files || []);
    } catch (err: any) {
      message.error(`加载IVR列表失败: ${err.message}`);
    } finally {
      setLoading(false);
    }
  };

  const viewConfig = async (filename: string) => {
    try {
      const res: any = await ivrApi.getConfig(filename);
      setCurrentFile(filename);
      setFileContent(JSON.stringify(res.data?.config || res.data?.raw || res.data, null, 2));
      setViewModal(true);
    } catch (err: any) {
      message.error(`加载配置失败: ${err.message}`);
    }
  };

  const editConfig = async (filename: string) => {
    try {
      const res: any = await ivrApi.getConfig(filename);
      setCurrentFile(filename);
      const config = res.data?.config;
      if (config) {
        editForm.setFieldsValue({
          name: config.name,
          nodetree: JSON.stringify(config.nodetree || [], null, 2),
        });
        setEditModal(true);
      } else {
        message.warning('该文件格式不支持在线编辑');
      }
    } catch (err: any) {
      message.error(`加载配置失败: ${err.message}`);
    }
  };

  const handleEditSave = async () => {
    try {
      const values = await editForm.validateFields();
      const nodetree = JSON.parse(values.nodetree);
      await ivrApi.updateConfig(currentFile, { name: values.name, nodetree });
      message.success('配置已更新');
      setEditModal(false);
      loadFiles();
    } catch (err: any) {
      message.error(`保存失败: ${err.message}`);
    }
  };

  const handleCreate = async () => {
    try {
      const values = await createForm.validateFields();
      const nodetree = JSON.parse(values.nodetree);
      await ivrApi.createConfig({ name: values.name, nodetree });
      message.success('配置已创建');
      setCreateModal(false);
      createForm.resetFields();
      loadFiles();
    } catch (err: any) {
      message.error(`创建失败: ${err.message}`);
    }
  };

  const handleDelete = async (filename: string) => {
    try {
      await ivrApi.deleteConfig(filename);
      message.success(`已删除: ${filename}`);
      loadFiles();
    } catch (err: any) {
      message.error(`删除失败: ${err.message}`);
    }
  };

  const columns = [
    { title: '文件名', dataIndex: 'name', key: 'name' },
    {
      title: '类型',
      dataIndex: 'type',
      key: 'type',
      render: (type: string) => <Tag color={type === 'txt' ? 'blue' : 'orange'}>{type.toUpperCase()}</Tag>,
    },
    {
      title: '大小',
      dataIndex: 'size',
      key: 'size',
      render: (size: number) => `${(size / 1024).toFixed(1)} KB`,
    },
    {
      title: '操作',
      key: 'actions',
      render: (_: any, record: any) => (
        <Space>
          <Button size="small" icon={<EyeOutlined />} onClick={() => viewConfig(record.name)}>查看</Button>
          {record.type === 'txt' && (
            <Button size="small" icon={<EditOutlined />} onClick={() => editConfig(record.name)}>编辑</Button>
          )}
          <Popconfirm title="确认删除此配置?" onConfirm={() => handleDelete(record.name)}>
            <Button size="small" danger icon={<DeleteOutlined />}>删除</Button>
          </Popconfirm>
        </Space>
      ),
    },
  ];

  return (
    <div>
      <Card title="IVR 语音导航配置" extra={
        <Button type="primary" icon={<PlusOutlined />} onClick={() => setCreateModal(true)}>
          新建IVR配置
        </Button>
      }>
        <Table columns={columns} dataSource={files} loading={loading} rowKey="name" />
      </Card>

      <Modal title={`查看配置: ${currentFile}`} open={viewModal} onCancel={() => setViewModal(false)} footer={null} width={800}>
        <pre style={{ background: '#f5f5f5', padding: 16, borderRadius: 4, maxHeight: 500, overflow: 'auto' }}>
          {fileContent}
        </pre>
      </Modal>

      <Modal title={`编辑配置: ${currentFile}`} open={editModal} onOk={handleEditSave} onCancel={() => setEditModal(false)} width={800}>
        <Form form={editForm} layout="vertical">
          <Form.Item name="name" label="流程名称" rules={[{ required: true }]}>
            <Input />
          </Form.Item>
          <Form.Item name="nodetree" label="节点配置 (JSON)" rules={[{ required: true }]}>
            <TextArea rows={20} style={{ fontFamily: 'monospace' }} />
          </Form.Item>
        </Form>
      </Modal>

      <Modal title="新建IVR配置" open={createModal} onOk={handleCreate} onCancel={() => setCreateModal(false)} width={800}>
        <Form form={createForm} layout="vertical">
          <Form.Item name="name" label="流程名称" rules={[{ required: true }]}>
            <Input placeholder="例：客服导航" />
          </Form.Item>
          <Form.Item name="nodetree" label="节点配置 (JSON)" rules={[{ required: true }]}
            initialValue={JSON.stringify([
              { action: "Start", label: "start", name: "开始", event: { IvrStarted: "play_welcome" } },
              { action: "Play", label: "play_welcome", name: "欢迎提示音", parm: { VoiceId: "welcome_prompt" }, event: { PlayFinished: "to_group" } },
              { action: "ToGroup", label: "to_group", name: "转接技能组", parm: { Gid: "1001" }, event: { TransFinished: "ivr_over" } },
              { action: "Over", label: "ivr_over", name: "流程结束" }
            ], null, 2)}>
            <TextArea rows={15} style={{ fontFamily: 'monospace' }} />
          </Form.Item>
        </Form>
      </Modal>
    </div>
  );
};

export default IVRManagement;
