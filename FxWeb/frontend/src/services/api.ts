import axios from 'axios';

const api = axios.create({
  baseURL: '/api',
  timeout: 10000,
});

// Request interceptor: attach JWT token
api.interceptors.request.use((config) => {
  const token = localStorage.getItem('token');
  if (token) {
    config.headers.Authorization = `Bearer ${token}`;
  }
  return config;
});

// Response interceptor: handle 401
api.interceptors.response.use(
  (response) => response.data,
  (error) => {
    if (error.response?.status === 401) {
      localStorage.removeItem('token');
      localStorage.removeItem('user');
      if (window.location.pathname !== '/login') {
        window.location.href = '/login';
      }
    }
    const message = error.response?.data?.detail || error.message;
    return Promise.reject(new Error(message));
  }
);

// Auth API
export const authApi = {
  login: (data: { identifier?: string; username: string; password: string }) =>
    api.post('/auth/login', data),
  me: () => api.get('/auth/me'),
};

// Super Enterprises API
export const superEnterpriseApi = {
  list: () => api.get('/super-enterprises'),
  get: (seid: number) => api.get(`/super-enterprises/${seid}`),
  create: (data: { name: string }) => api.post('/super-enterprises', data),
  update: (seid: number, data: { name?: string; status?: number }) =>
    api.put(`/super-enterprises/${seid}`, data),
  getConfigs: (seid: number) => api.get(`/super-enterprises/${seid}/configs`),
  setConfig: (seid: number, data: { key: string; value: string; description?: string }) =>
    api.put(`/super-enterprises/${seid}/configs`, data),
};

// Enterprises API
export const enterpriseApi = {
  list: (seid?: number) => api.get('/enterprises', { params: seid ? { seid } : {} }),
  get: (eid: number) => api.get(`/enterprises/${eid}`),
  create: (data: { seid: number; name: string; app_id: string; app_token: string; app_name: string }) =>
    api.post('/enterprises', data),
  update: (eid: number, data: Record<string, unknown>) => api.put(`/enterprises/${eid}`, data),
  delete: (eid: number) => api.delete(`/enterprises/${eid}`),
  getConfigs: (eid: number) => api.get(`/enterprises/${eid}/configs`),
  setConfig: (eid: number, data: { key: string; value: string; description?: string }) =>
    api.put(`/enterprises/${eid}/configs`, data),
  getAdmin: (eid: number, seid?: number) => api.get(`/enterprises/${eid}/admin`, { params: seid ? { seid } : {} }),
  setAdmin: (eid: number, data: { number: string; password: string; name?: string }, seid?: number) =>
    api.put(`/enterprises/${eid}/admin`, data, { params: seid ? { seid } : {} }),
};

// External Numbers API
export const externalNumberApi = {
  list: (params: { eid?: number; page?: number; page_size?: number }) =>
    api.get('/external-numbers', { params }),
  get: (id: number) => api.get(`/external-numbers/${id}`),
  create: (data: Record<string, unknown>) => api.post('/external-numbers', data),
  update: (id: number, data: Record<string, unknown>) => api.put(`/external-numbers/${id}`, data),
  delete: (id: number) => api.delete(`/external-numbers/${id}`),
};

// Accounts API
export const accountApi = {
  list: (params: { eid?: number; page?: number; page_size?: number }) =>
    api.get('/accounts', { params }),
  get: (uid: number) => api.get(`/accounts/${uid}`),
  create: (eid: number, data: {
    name: string; number: string; password: string;
    work_number?: string; attribute?: number; mode?: number;
  }) => api.post('/accounts', data, { params: { eid } }),
  update: (uid: number, data: Record<string, unknown>) => api.put(`/accounts/${uid}`, data),
  delete: (uid: number) => api.delete(`/accounts/${uid}`),
  getStates: (eid?: number) => api.get('/accounts/states', { params: eid ? { eid } : {} }),
  getStateConfigs: (eid?: number) => api.get('/accounts/state-configs', { params: eid ? { eid } : {} }),
};

// Groups API
export const groupApi = {
  list: (eid?: number) => api.get('/groups', { params: eid ? { eid } : {} }),
  get: (gid: number) => api.get(`/groups/${gid}`),
  create: (eid: number, data: {
    name: string; parent_id?: number; group_type?: number; seat_policy?: number;
  }) => api.post('/groups', data, { params: { eid } }),
  update: (gid: number, data: Record<string, unknown>) => api.put(`/groups/${gid}`, data),
  delete: (gid: number) => api.delete(`/groups/${gid}`),
  getMembers: (gid: number) => api.get(`/groups/${gid}/members`),
  addMember: (gid: number, eid: number, data: { uid: number; role?: number }) =>
    api.post(`/groups/${gid}/members`, data, { params: { eid } }),
  removeMember: (gid: number, uid: number) => api.delete(`/groups/${gid}/members/${uid}`),
};

// Calls API
export const callApi = {
  callIn: (data: unknown) => api.post('/calls/callin', data),
  callOut: (data: unknown) => api.post('/calls/callout', data),
  control: (data: unknown) => api.post('/calls/control', data),
  media: (data: unknown) => api.post('/calls/media', data),
  play: (data: unknown) => api.post('/calls/play', data),
  record: (data: unknown) => api.post('/calls/record', data),
  dtmf: (data: unknown) => api.post('/calls/dtmf', data),
};

// IVR API
export const ivrApi = {
  list: () => api.get('/ivr/list'),
  getConfig: (filename: string) => api.get(`/ivr/config/${filename}`),
  updateConfig: (filename: string, data: unknown) => api.post(`/ivr/config/${filename}`, data),
  createConfig: (data: unknown) => api.post('/ivr/config', data),
  deleteConfig: (filename: string) => api.delete(`/ivr/config/${filename}`),
};

// Gateways API
export const gatewayApi = {
  list: () => api.get('/gateways'),
  get: (name: string) => api.get(`/gateways/${name}`),
  add: (data: unknown) => api.post('/gateways', data),
  update: (name: string, data: unknown) => api.put(`/gateways/${name}`, data),
  delete: (name: string) => api.delete(`/gateways/${name}`),
  control: (name: string, action: string) =>
    api.post(`/gateways/${name}/control`, { gateway_name: name, action }),
};

// System API
export const systemApi = {
  modules: () => api.get('/system/modules'),
  health: () => api.get('/system/health'),
  info: () => api.get('/system/info'),
};

// CDR API
export const cdrApi = {
  list: (params: unknown) => api.get('/cdr', { params }),
  detail: (id: number) => api.get(`/cdr/${id}`),
};

export default api;
