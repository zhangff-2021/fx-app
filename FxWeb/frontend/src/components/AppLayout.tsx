import React from 'react';
import { Layout, Menu, theme, Button, Space, Typography } from 'antd';
import { Outlet, useNavigate, useLocation } from 'react-router-dom';
import {
  DashboardOutlined,
  PhoneOutlined,
  SettingOutlined,
  ApiOutlined,
  FileTextOutlined,
  MonitorOutlined,
  BankOutlined,
  TeamOutlined,
  UserOutlined,
  ApartmentOutlined,
  LogoutOutlined,
  AudioOutlined,
  DatabaseOutlined,
} from '@ant-design/icons';

const { Header, Sider, Content } = Layout;
const { Text } = Typography;

const menuItems = [
  { key: '/', icon: <DashboardOutlined />, label: '系统概览' },
  {
    key: 'org', icon: <BankOutlined />, label: '组织管理',
    children: [
      { key: '/super-enterprises', icon: <ApartmentOutlined />, label: '超级企业' },
      { key: '/enterprises', icon: <BankOutlined />, label: '企业管理' },
      { key: '/external-numbers', icon: <PhoneOutlined />, label: '外线管理' },
    ],
  },
  {
    key: 'seat', icon: <TeamOutlined />, label: '坐席管理',
    children: [
      { key: '/accounts', icon: <UserOutlined />, label: '坐席列表' },
      { key: '/groups', icon: <TeamOutlined />, label: '技能组' },
    ],
  },
  { key: '/calls', icon: <PhoneOutlined />, label: '呼叫管理' },
  { key: '/ivr', icon: <SettingOutlined />, label: 'IVR配置' },
  { key: '/gateways', icon: <ApiOutlined />, label: '网关管理' },
  { key: '/cdr', icon: <FileTextOutlined />, label: '通话记录' },
  { key: '/modules', icon: <MonitorOutlined />, label: '模块监控' },
  { key: '/sip-phone', icon: <AudioOutlined />, label: 'SIP话机' },
  { key: '/crm', icon: <DatabaseOutlined />, label: 'CRM客户管理' },
];

const AppLayout: React.FC = () => {
  const navigate = useNavigate();
  const location = useLocation();
  const { token: { colorBgContainer, borderRadiusLG } } = theme.useToken();

  const user = JSON.parse(localStorage.getItem('user') || '{}');

  const handleLogout = () => {
    localStorage.removeItem('token');
    localStorage.removeItem('user');
    navigate('/login');
  };

  const getOpenKeys = () => {
    const path = location.pathname;
    if (path.startsWith('/super-enterprises') || path.startsWith('/enterprises') || path.startsWith('/external-numbers')) return ['org'];
    if (path.startsWith('/accounts') || path.startsWith('/groups')) return ['seat'];
    return [];
  };

  return (
    <Layout style={{ minHeight: '100vh' }}>
      <Sider breakpoint="lg" collapsedWidth="80">
        <div style={{ height: 64, display: 'flex', alignItems: 'center', justifyContent: 'center' }}>
          <h1 style={{ color: '#fff', margin: 0, fontSize: 18 }}>FXCall</h1>
        </div>
        <Menu
          theme="dark"
          mode="inline"
          selectedKeys={[location.pathname]}
          defaultOpenKeys={getOpenKeys()}
          items={menuItems}
          onClick={({ key }) => {
            if (key.startsWith('/')) navigate(key);
          }}
        />
      </Sider>
      <Layout>
        <Header style={{
          padding: '0 24px', background: colorBgContainer,
          display: 'flex', justifyContent: 'space-between', alignItems: 'center',
        }}>
          <h2 style={{ margin: 0, lineHeight: '64px' }}>FXCall 通信管理平台</h2>
          <Space>
            <Text type="secondary">
              {user.name || '未登录'} ({user.role || '-'}) | seid:{user.seid} eid:{user.eid}
            </Text>
            <Button icon={<LogoutOutlined />} onClick={handleLogout} type="text">
              退出
            </Button>
          </Space>
        </Header>
        <Content style={{ margin: '24px 16px', padding: 24, background: colorBgContainer, borderRadius: borderRadiusLG }}>
          <Outlet />
        </Content>
      </Layout>
    </Layout>
  );
};

export default AppLayout;
