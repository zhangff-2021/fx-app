import React from 'react';
import { BrowserRouter, Routes, Route, Navigate } from 'react-router-dom';
import { ConfigProvider } from 'antd';
import zhCN from 'antd/locale/zh_CN';
import AppLayout from './components/AppLayout';
import Login from './pages/Login';
import Dashboard from './pages/Dashboard';
import Calls from './pages/Calls';
import IVR from './pages/IVR';
import Gateways from './pages/Gateways';
import CDR from './pages/CDR';
import Modules from './pages/Modules';
import SuperEnterprises from './pages/SuperEnterprises';
import Enterprises from './pages/Enterprises';
import Accounts from './pages/Accounts';
import Groups from './pages/Groups';
import ExternalNumbers from './pages/ExternalNumbers';
import SipPhone from './pages/SipPhone';
import CRM from './pages/CRM';

const RequireAuth: React.FC<{ children: React.ReactElement }> = ({ children }) => {
  const token = localStorage.getItem('token');
  if (!token) {
    return <Navigate to="/login" replace />;
  }
  return children;
};

const App: React.FC = () => {
  return (
    <ConfigProvider locale={zhCN}>
      <BrowserRouter>
        <Routes>
          <Route path="/login" element={<Login />} />
          <Route element={<RequireAuth><AppLayout /></RequireAuth>}>
            <Route path="/" element={<Dashboard />} />
            <Route path="/super-enterprises" element={<SuperEnterprises />} />
            <Route path="/enterprises" element={<Enterprises />} />
            <Route path="/external-numbers" element={<ExternalNumbers />} />
            <Route path="/accounts" element={<Accounts />} />
            <Route path="/groups" element={<Groups />} />
            <Route path="/calls" element={<Calls />} />
            <Route path="/ivr" element={<IVR />} />
            <Route path="/gateways" element={<Gateways />} />
            <Route path="/cdr" element={<CDR />} />
            <Route path="/modules" element={<Modules />} />
            <Route path="/sip-phone" element={<SipPhone />} />
            <Route path="/crm" element={<CRM />} />
          </Route>
        </Routes>
      </BrowserRouter>
    </ConfigProvider>
  );
};

export default App;
