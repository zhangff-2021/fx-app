import React, { useEffect, useState } from 'react';
import { Card, Table, Input, Button, Space, Tag, message } from 'antd';
import { SearchOutlined } from '@ant-design/icons';
import { cdrApi } from '../services/api';

const CDRList: React.FC = () => {
  const [records, setRecords] = useState<any[]>([]);
  const [loading, setLoading] = useState(false);
  const [total, setTotal] = useState(0);
  const [page, setPage] = useState(1);
  const [pageSize, setPageSize] = useState(20);
  const [caller, setCaller] = useState('');
  const [callee, setCallee] = useState('');

  useEffect(() => {
    loadRecords();
  }, [page, pageSize]);

  const loadRecords = async () => {
    setLoading(true);
    try {
      const res: any = await cdrApi.list({ page, page_size: pageSize, caller: caller || undefined, callee: callee || undefined });
      setRecords(res.data?.records || []);
      setTotal(res.data?.total || 0);
    } catch (err: any) {
      message.error(`加载通话记录失败: ${err.message}`);
    } finally {
      setLoading(false);
    }
  };

  const handleSearch = () => {
    setPage(1);
    loadRecords();
  };

  const columns = [
    { title: 'ID', dataIndex: 'id', key: 'id', width: 60 },
    { title: '呼叫ID', dataIndex: 'call_id', key: 'call_id', ellipsis: true },
    { title: '主叫', dataIndex: 'caller', key: 'caller' },
    { title: '被叫', dataIndex: 'callee', key: 'callee' },
    { title: '开始时间', dataIndex: 'start_time', key: 'start_time' },
    { title: '结束时间', dataIndex: 'end_time', key: 'end_time' },
    {
      title: '时长(秒)',
      dataIndex: 'duration',
      key: 'duration',
      sorter: (a: any, b: any) => a.duration - b.duration,
    },
    {
      title: '方向',
      dataIndex: 'direction',
      key: 'direction',
      render: (dir: string) => <Tag color={dir === 'inbound' ? 'blue' : 'green'}>{dir === 'inbound' ? '呼入' : '呼出'}</Tag>,
    },
    {
      title: '状态',
      dataIndex: 'status',
      key: 'status',
      render: (status: string) => (
        <Tag color={status === 'completed' ? 'green' : status === 'missed' ? 'red' : 'orange'}>{status}</Tag>
      ),
    },
  ];

  return (
    <Card title="通话记录 (CDR)" extra={
      <Space>
        <Input placeholder="主叫号码" value={caller} onChange={e => setCaller(e.target.value)} style={{ width: 150 }} />
        <Input placeholder="被叫号码" value={callee} onChange={e => setCallee(e.target.value)} style={{ width: 150 }} />
        <Button type="primary" icon={<SearchOutlined />} onClick={handleSearch}>查询</Button>
      </Space>
    }>
      <Table
        columns={columns}
        dataSource={records}
        loading={loading}
        rowKey="id"
        pagination={{
          current: page,
          pageSize,
          total,
          showSizeChanger: true,
          showTotal: (total) => `共 ${total} 条记录`,
          onChange: (p, ps) => { setPage(p); setPageSize(ps); },
        }}
      />
    </Card>
  );
};

export default CDRList;
