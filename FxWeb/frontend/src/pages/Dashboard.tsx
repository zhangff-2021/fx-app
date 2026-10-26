import React, { useEffect, useState } from 'react';
import { Card, Row, Col, Statistic, Spin, Tag, Space } from 'antd';
import {
  PhoneOutlined,
  ApiOutlined,
  CloudServerOutlined,
  CheckCircleOutlined,
  CloseCircleOutlined,
  SettingOutlined,
  FileTextOutlined,
} from '@ant-design/icons';
import { systemApi } from '../services/api';

const Dashboard: React.FC = () => {
  const [loading, setLoading] = useState(true);
  const [health, setHealth] = useState<any>(null);
  const [modules, setModules] = useState<any[]>([]);

  useEffect(() => {
    loadData();
  }, []);

  const loadData = async () => {
    try {
      const [healthRes, modulesRes] = await Promise.all([
        systemApi.health(),
        systemApi.modules(),
      ]);
      setHealth(healthRes.data);
      setModules(modulesRes.data?.modules || []);
    } catch (err) {
      console.error('Failed to load dashboard data:', err);
    } finally {
      setLoading(false);
    }
  };

  const getStatusColor = (status: string) => {
    switch (status) {
      case 'connected': return 'green';
      case 'running': return 'green';
      case 'disconnected': return 'red';
      case 'exited': return 'red';
      default: return 'default';
    }
  };

  if (loading) return <Spin size="large" style={{ display: 'block', margin: '100px auto' }} />;

  const runningModules = modules.filter(m => m.status === 'running').length;

  return (
    <div>
      <Row gutter={[16, 16]}>
        <Col xs={24} sm={12} lg={6}>
          <Card>
            <Statistic
              title="运行模块"
              value={runningModules}
              suffix={`/ ${modules.length}`}
              prefix={<CloudServerOutlined />}
              valueStyle={{ color: runningModules > 0 ? '#3f8600' : '#cf1322' }}
            />
          </Card>
        </Col>
        <Col xs={24} sm={12} lg={6}>
          <Card>
            <Statistic
              title="RabbitMQ"
              value={health?.rabbitmq?.status || 'unknown'}
              prefix={health?.rabbitmq?.status === 'connected' ? <CheckCircleOutlined /> : <CloseCircleOutlined />}
              valueStyle={{ color: health?.rabbitmq?.status === 'connected' ? '#3f8600' : '#cf1322' }}
            />
          </Card>
        </Col>
        <Col xs={24} sm={12} lg={6}>
          <Card>
            <Statistic
              title="Redis"
              value={health?.redis?.status || 'unknown'}
              prefix={health?.redis?.status === 'connected' ? <CheckCircleOutlined /> : <CloseCircleOutlined />}
              valueStyle={{ color: health?.redis?.status === 'connected' ? '#3f8600' : '#cf1322' }}
            />
          </Card>
        </Col>
        <Col xs={24} sm={12} lg={6}>
          <Card>
            <Statistic
              title="MySQL"
              value={health?.database?.status || 'unknown'}
              prefix={health?.database?.status === 'connected' ? <CheckCircleOutlined /> : <CloseCircleOutlined />}
              valueStyle={{ color: health?.database?.status === 'connected' ? '#3f8600' : '#cf1322' }}
            />
          </Card>
        </Col>
      </Row>

      <Card title="模块状态" style={{ marginTop: 24 }}>
        <Space wrap>
          {modules.map((mod) => (
            <Tag
              key={mod.name}
              color={getStatusColor(mod.status)}
              icon={mod.status === 'running' ? <CheckCircleOutlined /> : <CloseCircleOutlined />}
            >
              {mod.name} ({mod.container_name})
            </Tag>
          ))}
        </Space>
      </Card>

      <Row gutter={[16, 16]} style={{ marginTop: 24 }}>
        <Col xs={24} lg={12}>
          <Card title="快捷功能">
            <Space direction="vertical">
              <a href="/calls"><PhoneOutlined /> 呼叫管理 - 发起/控制通话</a>
              <a href="/ivr"><SettingOutlined /> IVR配置 - 管理语音导航流程</a>
              <a href="/gateways"><ApiOutlined /> 网关管理 - SIP网关配置</a>
              <a href="/cdr"><FileTextOutlined /> 通话记录 - 查看CDR话单</a>
            </Space>
          </Card>
        </Col>
        <Col xs={24} lg={12}>
          <Card title="服务连接信息">
            <Space direction="vertical" style={{ width: '100%' }}>
              <div>RabbitMQ: {health?.rabbitmq?.host}:{health?.rabbitmq?.port}</div>
              <div>Redis: {health?.redis?.host}:{health?.redis?.port}</div>
              <div>MySQL: {health?.database?.host}:{health?.database?.port}/{health?.database?.database}</div>
            </Space>
          </Card>
        </Col>
      </Row>
    </div>
  );
};

export default Dashboard;
