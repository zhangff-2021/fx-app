import React from 'react';
import { Card, Row, Col, Typography, Tag, Space, Divider, theme } from 'antd';
import {
  ContactsOutlined,
  RiseOutlined,
  RocketOutlined,
  FileDoneOutlined,
  ScheduleOutlined,
  CustomerServiceOutlined,
  BarChartOutlined,
  ThunderboltOutlined,
  SafetyOutlined,
  CheckCircleOutlined,
  DatabaseOutlined,
} from '@ant-design/icons';

const { Title, Paragraph, Text } = Typography;

interface ModuleItem {
  title: string;
  desc: string;
}

interface CrmModule {
  key: string;
  name: string;
  intro: string;
  color: string;
  icon: React.ReactNode;
  items: ModuleItem[];
}

const modules: CrmModule[] = [
  {
    key: 'customer',
    name: '客户信息管理',
    intro: 'CRM 的核心基础模块,统一管理客户档案、联系人与全生命周期。',
    color: '#1677ff',
    icon: <ContactsOutlined />,
    items: [
      { title: '客户主档管理', desc: '记录公司名称、行业、规模、区域、联系方式等基本信息' },
      { title: '联系人管理', desc: '记录客户方各关键人的姓名、职务、角色、沟通偏好等' },
      { title: '客户分类与分级', desc: '按价值、行业、购买行为等维度分层(高价值/潜在/普通)' },
      { title: '客户生命周期管理', desc: '首次接触→成交→续约→流失预警的全周期跟踪' },
      { title: '去重与数据清洗', desc: '基于手机号/邮箱/公司名自动识别重复客户并合并' },
    ],
  },
  {
    key: 'sales',
    name: '销售管理',
    intro: '覆盖从线索到成交的完整销售流程,数据驱动业绩增长。',
    color: '#13c2c2',
    icon: <RiseOutlined />,
    items: [
      { title: '线索管理', desc: '多渠道采集(表单/展会/广告/名片)、清洗去重、评分与自动分配' },
      { title: '商机与销售管道', desc: '定义销售阶段,可视化管道进展' },
      { title: '赢率预测', desc: '基于阶段赢率×金额预测营收,辅助管理层决策' },
      { title: '销售活动记录', desc: '通话、拜访、邮件、会议等沟通记录结构化存档' },
      { title: '销售团队管理', desc: '任务分配、绩效考核、目标追踪' },
    ],
  },
  {
    key: 'marketing',
    name: '市场营销',
    intro: '帮助企业精准获客与线索培育,实现品效合一。',
    color: '#fa541c',
    icon: <RocketOutlined />,
    items: [
      { title: '营销活动管理', desc: '策划与执行 SEM、展会、直播、邮件等多渠道活动,追踪预算与 ROI' },
      { title: '线索打分(Scoring)', desc: '根据客户画像(行业/岗位/规模)和行为(打开邮件/访问页面)自动评分' },
      { title: '营销自动化', desc: '基于行为触发自动发送序列邮件/短信,滴灌式线索培育' },
      { title: '客户细分', desc: '按行为、偏好、购买历史等维度精准分组,定向营销' },
      { title: 'MQL→SQL 交接', desc: '定义营销合格线索到销售合格线索的转化标准' },
    ],
  },
  {
    key: 'quote',
    name: '报价、合同与订单',
    intro: '管理从报价到回款的商务流程,缩短成交周期。',
    color: '#722ed1',
    icon: <FileDoneOutlined />,
    items: [
      { title: '报价管理(CPQ)', desc: '产品配置、定价、折扣策略、兼容性校验' },
      { title: '合同管理', desc: '合同模板、审批流程、电子签章' },
      { title: '订单管理', desc: '订单创建、交付跟踪' },
      { title: '回款与发票', desc: '回款计划、发票关联、逾期提醒' },
    ],
  },
  {
    key: 'task',
    name: '活动与任务协同',
    intro: '保障团队高效协作与执行节奏,事不过夜。',
    color: '#52c41a',
    icon: <ScheduleOutlined />,
    items: [
      { title: '日程与任务管理', desc: '待办事项、重复任务、优先级排序' },
      { title: '拜访计划与签到', desc: '外勤拜访路线规划、GPS 签到' },
      { title: '提醒与通知', desc: '跟进逾期提醒、阶段推进提醒、移动端推送' },
      { title: '与日历/邮件/IM 联动', desc: '统一入口管理所有沟通' },
    ],
  },
  {
    key: 'service',
    name: '客服与工单(售后服务)',
    intro: '提升客户满意度与留存率,把售后变成续约起点。',
    color: '#eb2f96',
    icon: <CustomerServiceOutlined />,
    items: [
      { title: '多渠道工单受理', desc: '邮件、电话、网页、微信/企微、App 内反馈统一入库' },
      { title: 'SLA 管理', desc: '定义响应时限、解决时限、升级规则,逾期自动报警' },
      { title: '知识库', desc: '标准问答、操作指南、故障库,支持客户自助服务' },
      { title: '客户满意度调查', desc: 'NPS 评分、满意度反馈收集' },
      { title: '客户成功管理', desc: '使用度监控(DAU/MAU)、续约预警、增购/交叉销售机会识别' },
    ],
  },
  {
    key: 'analytics',
    name: '数据分析与报表',
    intro: '用数据驱动决策,从"拍脑袋"到"看仪表盘"。',
    color: '#faad14',
    icon: <BarChartOutlined />,
    items: [
      { title: '实时仪表盘', desc: '新增线索数、转化率、赢单率、平均客单价、销售周期等核心指标' },
      { title: '销售漏斗分析', desc: '各阶段转化率与瓶颈识别' },
      { title: '销售预测', desc: '基于历史数据的滚动预测与准确度追踪' },
      { title: '绩效报表', desc: '团队/个人业绩排名、目标达成率' },
      { title: '营销 ROI 分析', desc: '各渠道投入产出比评估' },
    ],
  },
  {
    key: 'workflow',
    name: '流程自动化与审批',
    intro: '减少人工操作、规范业务流程,让系统替人跑流程。',
    color: '#2f54eb',
    icon: <ThunderboltOutlined />,
    items: [
      { title: '工作流引擎', desc: '规则触发、自动分配、状态流转' },
      { title: '审批流', desc: '合同审批、折扣审批、报价核准等多级审批' },
      { title: '自动化规则', desc: '线索自动分配、逾期自动提醒、沉睡线索自动再激活' },
    ],
  },
  {
    key: 'security',
    name: '权限与安全',
    intro: '保障数据安全与合规,谁该看什么、动了什么都有据可查。',
    color: '#f5222d',
    icon: <SafetyOutlined />,
    items: [
      { title: '角色与权限管理', desc: '按角色、部门、层级设置数据访问范围' },
      { title: '字段级权限', desc: '敏感字段(如价格、合同金额)按角色可见/隐藏' },
      { title: '操作审计日志', desc: '记录所有数据变更操作,满足合规审计需求' },
    ],
  },
];

const coreGoals = [
  { icon: <RiseOutlined />, title: '提升销售效率', desc: '从线索到回款全流程自动化' },
  { icon: <CustomerServiceOutlined />, title: '优化客户体验', desc: '统一视图 360° 了解客户' },
  { icon: <BarChartOutlined />, title: '驱动业务增长', desc: '数据驱动决策与预测' },
];

const Crm: React.FC = () => {
  const { token } = theme.useToken();

  return (
    <div style={{ padding: '0 8px' }}>
      {/* Hero */}
      <Card
        bordered={false}
        style={{
          marginBottom: 24,
          background: `linear-gradient(135deg, ${token.colorPrimary} 0%, #722ed1 100%)`,
          color: '#fff',
        }}
        styles={{ body: { padding: '32px 40px' } }}
      >
        <Space align="center" size={16} style={{ marginBottom: 12 }}>
          <DatabaseOutlined style={{ fontSize: 32 }} />
          <Title level={2} style={{ color: '#fff', margin: 0 }}>CRM 客户关系管理系统</Title>
        </Space>
        <Paragraph style={{ color: 'rgba(255,255,255,0.9)', fontSize: 15, marginBottom: 20 }}>
          一套帮助企业全面管理客户关系的软件平台,核心目标是 <b>提升销售效率、优化客户体验、驱动业务增长</b>。
        </Paragraph>
        <Row gutter={16}>
          {coreGoals.map((g) => (
            <Col xs={24} sm={8} key={g.title}>
              <div
                style={{
                  background: 'rgba(255,255,255,0.15)',
                  borderRadius: 8,
                  padding: '12px 16px',
                  backdropFilter: 'blur(4px)',
                }}
              >
                <Space>
                  <span style={{ fontSize: 20 }}>{g.icon}</span>
                  <div>
                    <div style={{ fontWeight: 600 }}>{g.title}</div>
                    <div style={{ fontSize: 12, color: 'rgba(255,255,255,0.8)' }}>{g.desc}</div>
                  </div>
                </Space>
              </div>
            </Col>
          ))}
        </Row>
      </Card>

      {/* Modules Grid */}
      <Title level={3} style={{ marginTop: 8, marginBottom: 4 }}>功能模块导览</Title>
      <Paragraph type="secondary" style={{ marginBottom: 24 }}>
        共 9 大核心模块,覆盖客户全生命周期。以下为各模块的核心能力清单。
      </Paragraph>

      <Row gutter={[20, 20]}>
        {modules.map((m) => (
          <Col xs={24} md={12} lg={8} key={m.key}>
            <Card
              hoverable
              style={{ height: '100%' }}
              styles={{ body: { padding: 0 } }}
            >
              {/* Header strip */}
              <div
                style={{
                  background: `linear-gradient(135deg, ${m.color} 0%, ${m.color}cc 100%)`,
                  padding: '20px 24px',
                  color: '#fff',
                }}
              >
                <Space align="center" size={12}>
                  <span style={{ fontSize: 28 }}>{m.icon}</span>
                  <div>
                    <div style={{ fontSize: 18, fontWeight: 600 }}>{m.name}</div>
                    <Tag color="rgba(255,255,255,0.25)" style={{ color: '#fff', border: 'none', marginTop: 4 }}>
                      {m.items.length} 项核心能力
                    </Tag>
                  </div>
                </Space>
              </div>

              {/* Body */}
              <div style={{ padding: '20px 24px' }}>
                <Paragraph
                  type="secondary"
                  style={{ marginBottom: 16, fontSize: 13, minHeight: 40 }}
                >
                  {m.intro}
                </Paragraph>
                <Divider style={{ margin: '0 0 12px 0' }} />
                <Space direction="vertical" size={10} style={{ width: '100%' }}>
                  {m.items.map((it) => (
                    <div key={it.title} style={{ display: 'flex', alignItems: 'flex-start', gap: 8 }}>
                      <CheckCircleOutlined
                        style={{ color: m.color, marginTop: 4, flexShrink: 0 }}
                      />
                      <div style={{ flex: 1 }}>
                        <Text strong style={{ fontSize: 13 }}>{it.title}</Text>
                        <div style={{ color: 'rgba(0,0,0,0.55)', fontSize: 12, marginTop: 2 }}>
                          {it.desc}
                        </div>
                      </div>
                    </div>
                  ))}
                </Space>
              </div>
            </Card>
          </Col>
        ))}
      </Row>

      {/* Footer hint */}
      <Card
        bordered={false}
        style={{ marginTop: 32, background: token.colorFillAlter }}
      >
        <Space direction="vertical" size={4}>
          <Text strong>使用提示</Text>
          <Text type="secondary">
            本页面为 CRM 系统功能导览。各模块的实际页面将在后续版本中陆续上线,届时可在本菜单下访问。
          </Text>
        </Space>
      </Card>
    </div>
  );
};

export default Crm;
