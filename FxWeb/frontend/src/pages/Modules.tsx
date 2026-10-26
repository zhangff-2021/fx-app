import React, { useEffect, useState } from 'react';
import { Card, Table, Tag, Button, message, Descriptions } from 'antd';
import { ReloadOutlined, CheckCircleOutlined, CloseCircleOutlined } from '@ant-design/icons';
import { systemApi } from '../services/api';

const ModuleMonitor: React.FC = () => {
  const [modules, setModules] = useState<any[]>([]);
  const [loading, setLoading] = useState(false);
  const [systemInfo, setSystemInfo] = useState<any>(null);

  useEffect(() => {
    loadData();
  }, []);

  const loadData = async () => {
    setLoading(true);
    try {
      const [modulesRes, infoRes] = await Promise.all([
        systemApi.modules(),
        systemApi.info(),
      ]);
      setModules((modulesRes as any).data?.modules || []);
      setSystemInfo((infoRes as any).data);
    } catch (err: any) {
      message.error(`加载模块状态失败: ${err.message}`);
    } finally {
      setLoading(false);
    }
  };

  const columns = [
    { title: '模块名称', dataIndex: 'name', key: 'name' },
    { title: '容器名称', dataIndex: 'container_name', key: 'container_name' },
    { title: '描述', dataIndex: 'description', key: 'description' },
    {
      title: '状态',
      dataIndex: 'status',
      key: 'status',
      render: (status: string) => {
        const color = status === 'running' ? 'green' : status === 'exited' ? 'red' : 'default';
        const icon = status === 'running' ? <CheckCircleOutlined /> : <CloseCircleOutlined />;
        return <Tag color={color} icon={icon}>{status}</Tag>;
      },
    },
  ];

  return (
    <div>
      <Card title="系统模块监控" extra={
        <Button icon={<ReloadOutlined />} onClick={loadData} loading={loading}>刷新</Button>
      }>
        <Table columns={columns} dataSource={modules} loading={loading} rowKey="name" />
      </Card>

      {systemInfo && (
        <Card title="系统信息" style={{ marginTop: 16 }}>
          <Descriptions bordered column={2}>
            <Descriptions.Item label="操作系统">{systemInfo.platform}</Descriptions.Item>
            <Descriptions.Item label="Python版本">{systemInfo.python_version}</Descriptions.Item>
            <Descriptions.Item label="主机名">{systemInfo.hostname}</Descriptions.Item>
            <Descriptions.Item label="架构">{systemInfo.architecture}</Descriptions.Item>
          </Descriptions>
        </Card>
      )}
    </div>
  );
};

export default ModuleMonitor;
