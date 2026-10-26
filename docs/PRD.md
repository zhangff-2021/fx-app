# FX 呼叫中心平台 · Web 前后端产品需求文档（PRD）

| 项 | 内容 |
|---|---|
| 文档版本 | v0.1（草稿） |
| 日期 | 2026-10-26 |
| 作者 | FxDev 平台团队 |
| 状态 | 评审中 |
| 配套代码 | `FxWeb/`（web-backend: NestJS / web-admin: Vue3） |

> 本文档在现有 **FxDev 呼叫中心平台**（基于 FreeSWITCH 1.6.19 + C 微服务 FxAPI）基础上，定义**新增的 Web 前后端层**的产品需求、架构、接口规范与落地路线。现有系统已具备完整的语音/呼叫能力，但**没有任何 Web 界面**；本 PRD 的目标是把"管理后台 + 坐席工作台 + 实时监控"产品化。

---

## 1. 产品概述

### 1.1 背景
现有平台能力：
- **电话核心**：FreeSWITCH 1.6.19 定制（MCCP 呼叫处理层），自定义模块 `mod_ai_stream` / `mod_unimrcp`（ASR/TTS）/ `mod_amqp`（事件总线）/ `mod_sofia`（SIP）；SIP 内部端口 `9060`、外部 `9080`。
- **应用层**：C 语言微服务集群（FxAPI，经 Apache2 模块暴露 HTTP），含 PXMS / RAMS / ACMS / CCMS / ECMS / GCMS / PCMS / CIMS / VCMS / NLPS / DBMS 等模块。
- **基础设施**：MySQL 5.7、Redis 4.0.0（端口 `9900`）、RabbitMQ 3.8.9（端口 `5672` / 管理 `15672`），全部以 Docker `--network host` 部署。
- **数据模型**：已存在 37 张业务表，天然是 `super_enterprise → enterprise → group → account` 两级租户模型。
- **IVR / 话术**：`FxApp/IVR/` 下 JSON/XML 流程，库中 `fx_word_*` 系列表支撑话术流引擎。

**缺口**：以上全部是后端/通信能力，**缺少面向人的 Web 操作界面**——企业管理员无法自助配置租户/坐席/网关/话术，坐席没有图形化工作台，管理人员看不到实时监控。

### 1.2 目标
构建一套 **Web 控制台 + 坐席工作台**，让平台的配置、运营、监控全面可视化，覆盖平台方、企业方、班组、坐席四类日常使用场景。

### 1.3 产品定位
**多租户 SaaS 呼叫中心平台**。平台运营方（运维管理员 + 超级企业管理员）管理租户与企业；每个子企业是独立租户，数据以 `enterprise_id` 贯穿隔离。

### 1.4 范围
- **本期（MVP，见第 11 节）**：企业管理后台、坐席工作台、实时监控。
- **二期**：报表统计、质检录音、AI 辅助。
- **不在范围**：改造现有 C 微服务与 FreeSWITCH 核心逻辑（Web 仅在其之上做配置与呈现）。

---

## 2. 术语与现有系统背景

| 术语 | 含义 |
|---|---|
| FreeSWITCH / MCCP | 开源电话引擎及其定制层（Media Call Control Process），提供 SIP/媒体能力 |
| FxAPI | 现有 C 微服务集合，经 Apache2 模块暴露 HTTP |
| 租户 (enterprise) | 一个子企业客户，数据隔离单元 |
| 超级企业 (super_enterprise) | 平台顶端企业/运营主体 |
| 坐席 (account) | 一线接线人员，对应 `fx_account` |
| 班组 (group) | 坐席分组，对应 `fx_group` |
| 话术 (word) | IVR/语音导航流程与脚本，对应 `fx_word_*` |
| 运维管理员 | 平台级运维角色，负责系统与企业开通 |

---

## 3. 用户角色与 RBAC

### 3.1 五种角色（按层级）
1. **呼叫中心运维管理员** —— 平台级运维，开通/管理超级企业与系统资源，对应 Web 专用账号（`web_user`，`enterprise_id` 为空）。
2. **超级企业管理员 (super_enterprise)** —— 管理超级企业及其下子企业、全局配额。
3. **子企业管理员 (enterprise)** —— 管理本企业：组织、通信资源、话术、策略。
4. **班长·组长 (group)** —— 班组内坐席管理、监听/强插/抢接、班组监控。
5. **坐席 (account)** —— 登录工作台、处理呼叫、使用话术辅助。

> 班长与坐席均为 `fx_account` 实体；以账号属性区分是否为组长。运维管理员与各级企业管理员使用 `web_user` 登录。

### 3.2 权限模型
- **RBAC**：角色 → 权限点（菜单 + 操作）。权限点细到"查看/新增/编辑/删除/导出"等动作。
- **租户隔离**：所有业务查询强制携带 `enterprise_id`；企业管理员仅能访问本企业数据，运维/超级企业可跨企业。
- **数据归属**：
  - `web_user` / `web_role` / `web_permission` / `web_user_role` / `web_session` / `web_audit_log` 为 Web 专用，见第 9 节。
  - 坐席与组长的角色来自 `fx_account` 的账号类型/组长标识。

---

## 4. 总体架构

```mermaid
graph TD
    Browser[浏览器 / 坐席客户端]
    subgraph Web层 FxWeb
        Admin[fx-web-admin<br/>Vue3 + Nginx]
        API[fx-web<br/>NestJS API + WebSocket]
    end
    subgraph 现有系统
        FS[FreeSWITCH / MCCP]
        CAPI[Apache2 + FxAPI<br/>C 微服务]
        MQ[RabbitMQ]
        DB[(MySQL fx_dev_db)]
        RD[(Redis 9900)]
    end
    Browser -->|HTTPS| Admin
    Admin -->|/api/v1| API
    API -->|直连读写| DB
    API -->|订阅事件| MQ
    API -->|发布配置变更| MQ
    CAPI -->|读写| DB
    CAPI -->|发布状态/呼叫事件| MQ
    FS -->|SIP/RTP + ESL| CAPI
    API -->|缓存/会话| RD
```

### 4.1 Web 层与现有系统的边界（关键决策）
- **Web 后端直连 MySQL 读写业务表**（用户确认 Q5=B），不绕过、也不重复实现 FxAPI 的业务逻辑。
- **需要通知 C 后端时，Web 通过 RabbitMQ 发消息**（如配置变更需 C 重新加载）。
- **C 产生的实时状态/呼叫事件**通过 RabbitMQ 发布，Web 订阅后推送给浏览器（见第 8.4 节）。
- **职责划分**：

| 能力 | 归属 | 说明 |
|---|---|---|
| 租户/企业/组织/资源配置、话术/IVR 内容、策略、RBAC | **Web 写，C 读/消费** | Web 改完发 MQ 通知 C 重载 |
| 实时呼叫状态、通话录音/会话记录产生 | **C 写** | Web 读（`fx_account_realtime_state`、`fx_session_record`）并订阅 MQ 事件 |
| 坐席登录态、Token | **Web** | JWT 自管 |
| 语音媒体、SIP 信令 | **FreeSWITCH / C** | Web 不触碰 |

### 4.2 风险与对策
- **双写一致性**：Web 与 C 都可能写同一批表（如 `fx_account`）。对策：明确"谁拥有写"的边界表（上表）；Web 仅对"配置类"表拥有写权，实时类表由 C 独占写，Web 只读。
- **配置生效延迟**：Web 改配置后 C 需重载。对策：统一 MQ 主题 `fx.web.config.updated`（携带 `enterprise_id` + 变更类型），C 消费后热加载；Web 界面给出"已生效/待生效"状态。
- **密钥暴露**：沿用现有仓库安全策略，`.env` / 证书不入库（见根 `.gitignore`）。

---

## 5. 技术选型

| 层 | 选型 | 说明 |
|---|---|---|
| Web 后端 | **Python 3.11 + FastAPI + Uvicorn** | 直连 MySQL/Redis/RabbitMQ，复用现有 infra（实际工程见 §16.2） |
| Web 前端 | **React 19 + Ant Design 6 + Vite + TypeScript** | 中后台生态成熟；JsSIP 浏览器软电话 |
| 实时 | **前端 REST 轮询**（当前实现）；规划演进为 WebSocket + MQ 事件 | 坐席态/监控，见 §8 |
| 鉴权 | **JWT（Bearer）+ bcrypt** | 当前为硬编码超级管理员 + `fx_account.attribute` 派生角色；RBAC 目标见 §9 |
| 数据 | **MySQL（直连 fx_dev_db，并同步 freeswitch.fx_mccp_account）+ Redis** | 复用现有实例 |
| 消息 | **RabbitMQ（复用现有，FxApp 私有协议）** | Web→C 呼叫控制 / 目录 |
| 部署 | **Docker：`fxweb-backend`(FastAPI) + `fxweb-frontend`(nginx+React)** | 融入现有 host 网络栈（见 §10.3） |

---

> **技术选型已据实际实现确定**：经对仓库内 `FxWeb/` 工程的核查，后端采用 **Python（FastAPI）**、前端采用 **React/Ant Design**，目录为 `backend`/`frontend`，与最初规划（NestJS/Vue）不同，第 5 节已据此修正。以下 §6–§13 为基于实际实现的方案细化；关于 RBAC、`fx_word_*` vs 文件式 IVR、`cdr_records` 表名、实时轮询 vs WebSocket、跨库写入等仍与代码存在差异，详见 [第 16 节](#16-工程现状分析fxweb-实际实现) 与 [第 17 节](#17-与-prd-规划的差异)。

## 6. 后端设计（backend / Python FastAPI）

### 6.1 工程结构（位于 `FxWeb/backend/`）
> 实际工程结构见 [§16.2](#162-后端结构fxwebbackend)：`main.py` + `routers/`（auth、super_enterprises、enterprises、accounts、groups、external_numbers、gateways、calls、ivr、cdr、freeswitch、system）+ `services/`（database、rabbitmq、redis_service、auth）。以下为基于该结构的设计细化。

### 6.2 API 设计规范（实际实现 / Q11=A 演进）
- **风格**：RESTful + JSON，基址 `/api`（当前实现未带版本前缀，无 `/v1`），如 `POST /api/auth/login`、`GET /api/accounts`、`POST /api/calls/originate`。
- **鉴权**：`Authorization: Bearer <JWT>`。
- **统一响应体**：
  ```json
  { "code": 0, "message": "ok", "data": {}, "traceId": "..." }
  ```
  `code=0` 成功；非 0 为业务错误；HTTP 状态码仅表示传输层（401/403/404/500 等）。
- **分页**：`GET /xxx?page=1&pageSize=20`，响应 `data.list` + `data.total`。
- **错误码**：分层——HTTP 码（传输）+ 业务码（如 `AUTH_*`、`TENANT_*`、`AGENT_*`）。
- **文档**：FastAPI 自动生成 OpenAPI/Swagger（`/docs`、`/openapi.json`）。
- **多租户**：鉴权守卫从 JWT 解析 `enterprise_id`（实际在 `fx_account` 中以 `enterprise_id`/`attribute` 体现），所有查询自动注入租户过滤；运维/超级企业可带 `?targetEnterpriseId=` 跨企业。

### 6.3 数据访问（实际实现）
- 当前使用 `mysql-connector-python` 直连 `fx_dev_db`（见 `services/database.py`），复用并写入现有表（如 `freeswitch.fx_mccp_account`）；连接池由 `_get_fs_connection()` 管理。
- 目标设计：新增 Web 表见第 9 节，并补充 `web_audit_log`（谁、何时、改了哪张表哪行）。
- 涉及 C 需感知的变更，写库后发 MQ 消息（FxApp 私有协议，见 §16.6），主题建议 `fx.web.config.updated`。

### 6.4 实时通信（当前 REST 轮询 / 目标 WebSocket）
- **当前实现**：前端以 REST 轮询方式拉取坐席状态、通话列表等（见 §16.5 实时性分析），后端无 WebSocket 网关。
- **目标设计**：`monitor` 模块建立 WebSocket 网关；客户端按 `enterprise_id`/`group_id` 订阅房间。
- 启动即订阅 RabbitMQ 主题 `fx.agent.state`、`fx.call.state`、`fx.session.record`（FxApp 私有协议事件）。
- 收到事件 → 转发到对应 WebSocket 房间。
- **兜底**：定时（如 3s）轮询 `fx_account_realtime_state` 修正可能的事件丢失。

### 6.5 鉴权与 RBAC（Q9=A，目标设计）
> 当前实现为：硬编码超级管理员 `admin` + `fx_account.attribute` 派生角色（super_admin/enterprise_admin/agent/inspector），见 §16.4。以下为待补齐的目标设计。
- 登录：`web_user`（管理员类）走 `username+password(bcrypt)`；坐席/组长走 `fx_account`（手机号/分机 + 密码，直读库校验，密码方案见 9.3），默认口令改由环境变量 `FX_DEFAULT_ADMIN_PASSWORD` 注入（见 §16.8）。
- 登录成功签发 JWT（含 `userId`、`enterprise_id`、`role`、过期时间），Redis 存刷新令牌；JWT 密钥由 `JWT_SECRET_KEY` 环境变量注入（禁止弱默认值上线）。
- RBAC 守卫按路由所需的权限点校验 `web_user_role` / 账号角色。
- 统一登出、改密、Token 刷新接口。

---

## 7. 前端设计（frontend / React）

### 7.1 工程结构（位于 `FxWeb/frontend/`）
> 实际工程结构见 [§16.3](#163-前端结构fxwebfrontend)：React 19 + Ant Design 6 + Vite + TypeScript + JsSIP；路由在 `App.tsx`，API 封装在 `services/api.ts`，软电话在 `services/sipService.ts`。以下为基于该结构的设计细化。

### 7.2 技术栈与规范
- React 19（函数组件 + Hooks）+ TypeScript + Vite 8 + Ant Design 6 + react-router-dom 7 + axios；状态管理用 React 上下文 / 轻量 store。
- `axios` 封装统一带上 `Bearer` 与 `enterprise_id`（实际为 `seid`/`eid`）；响应拦截统一解 `code` 并处理 401 跳转。
- 实时：当前为 REST 轮询；规划引入 WebSocket 客户端（断线自动重连、按页面订阅房间），坐席工作台/监控页常驻。
- UI 规范：Ant Design 主题；状态用颜色标签（示闲绿/示忙灰/通话红/小休黄）；表格分页统一。

### 7.3 页面与路由（按角色）
| 角色 | 主要页面 |
|---|---|
| 运维管理员 | 超级企业列表、企业开通/配额、系统参数、全局审计 |
| 超级/子企业管理员 | 企业管理后台全部（组织/资源/话术/策略/RBAC/审计） |
| 班长·组长 | 班组视图、坐席监控（监听/强插/抢接）、班组报表入口 |
| 坐席 | 登录、工作台（状态/弹屏/呼叫控制/话术辅助/记录） |

### 7.4 核心页面说明
- **登录页**：区分系统管理员登录（`admin`，`seid=0`）与坐席/企业管理员登录（`fx_account` 手机号/分机 + `identifier` 定位企业）。
- **企业管理后台**：
  - 组织：班组 CRUD、坐席 CRUD（关联 `fx_group_account`）、状态配置。
  - 资源：网关、SIP/外线号码、并发配置。
  - 话术/IVR：当前以 `FxApp/IVR` 文件（txt/json）形式管理（见 §16.5），规划迁移至 `fx_word_*` 表或保留文件并做版本化。
  - 策略：工作时段、防骚扰、黑名单（呼入/呼出）。
  - 系统：角色权限管理、操作审计查询。
- **坐席工作台**：状态切换条 → 来电弹屏（客户信息+历史+话术提示）→ 呼叫控制（接听/挂断/转接/保持/三方）→ 话术辅助（按节点推送、记录交互）→ 通话记录与回访；坐席话机由 **JsSIP 浏览器 WebRTC 软电话**实现（见 §16.3）。
- **实时监控大屏**：坐席实时态看板（按企业/班组、状态分布图）、实时呼叫量/队列（规划 WebSocket 推送）、班组监控（监听/强插/抢接）、异常告警。

---

## 8. 实时通信与消息设计

### 8.1 时序
```mermaid
sequenceDiagram
    participant FS as FreeSWITCH
    participant C as C微服务(FxAPI)
    participant MQ as RabbitMQ
    participant API as fx-web(NestJS)
    participant WS as WebSocket
    participant UI as 浏览器
    FS->>C: 呼叫/状态事件(ESL)
    C->>MQ: 发布 fx.agent.state / fx.call.state
    C->>DB: 写 fx_account_realtime_state
    API->>MQ: 订阅
    MQ->>API: 推送事件
    API->>WS: 广播给房间内客户端
    WS->>UI: 实时刷新坐席态/监控
    Note over API,DB: 兜底: 定时轮询 fx_account_realtime_state
```

### 8.2 MQ 主题约定
| 方向 | 主题 | 负载 |
|---|---|---|
| C → Web | `fx.agent.state` | 坐席状态变更（enterprise_id, account_id, state） |
| C → Web | `fx.call.state` | 呼叫生命周期事件 |
| C → Web | `fx.session.record` | 通话记录产生/更新通知 |
| Web → C | `fx.web.config.updated` | 配置变更（enterprise_id, type: gateway/account/ivr/policy）触发 C 重载 |

### 8.3 前端 WebSocket 协议（建议）
- 连接：`wss://<host>/ws?token=<JWT>`。
- 订阅：`{action:"subscribe", room:"monitor:enterprise:<id>"}`。
- 推送：`{type:"agent.state", payload:{...}}` / `{type:"call.state", payload:{...}}`。

---

## 9. 数据模型设计

### 9.1 复用现有表（fx_dev_db，关键）
| 表 | 用途 | Web 访问 |
|---|---|---|
| `fx_super_enterprise` / `fx_super_enterprise_config` | 超级企业 | 读/写（运维） |
| `fx_enterprise` / `fx_enterprise_config` | 子企业/租户 | 读/写 |
| `fx_gateway` / `fx_gateway_config` / `fx_gateway_concurrency` / `fx_external_number` | 网关/号码 | 读/写 |
| `fx_account` / `fx_account_realtime_state` / `fx_account_state_record` / `fx_account_state_config` | 坐席/状态 | 读（+写配置） |
| `fx_group` / `fx_group_account` / `fx_group_config` | 班组 | 读/写 |
| `fx_pstn_phone` / `fx_sip_phone` / `fx_sip_phone_state_record` | 号码 | 读/写 |
| `fx_day_work_time` / `fx_anti_harass` / `fx_blacklist_*` | 策略 | 读/写 |
| `fx_word_*` | 话术/IVR | 读/写 |
| `fx_session_record` / `fx_session_detail_record` | 通话记录 | 只读（C 写） |
| `statistics_for_*` | 统计 | 只读 |

### 9.2 新增 Web 专用表（建议 DDL 概要）
```sql
-- Web 登录账号（管理员类：运维/超级企业/子企业）
CREATE TABLE web_user (
  id            BIGINT PRIMARY KEY AUTO_INCREMENT,
  enterprise_id BIGINT NULL,            -- 运维管理员为 NULL
  username      VARCHAR(64) NOT NULL UNIQUE,
  password_hash VARCHAR(128) NOT NULL,   -- bcrypt
  real_name     VARCHAR(64),
  phone         VARCHAR(32),
  status        TINYINT DEFAULT 1,       -- 1 启用 0 禁用
  last_login_at DATETIME,
  created_at    DATETIME DEFAULT CURRENT_TIMESTAMP,
  updated_at    DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE web_role (
  id            BIGINT PRIMARY KEY AUTO_INCREMENT,
  enterprise_id BIGINT NULL,
  code          VARCHAR(64) NOT NULL,    -- 如 OPS/SUPER_ADMIN/ENT_ADMIN/GROUP_LEAD
  name          VARCHAR(64),
  remark        VARCHAR(255)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE web_permission (
  id         BIGINT PRIMARY KEY AUTO_INCREMENT,
  code       VARCHAR(128) NOT NULL UNIQUE, -- 如 tenant:create
  name       VARCHAR(64),
  module     VARCHAR(64)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE web_role_permission (
  role_id       BIGINT NOT NULL,
  permission_id BIGINT NOT NULL,
  PRIMARY KEY (role_id, permission_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE web_user_role (
  user_id BIGINT NOT NULL,
  role_id BIGINT NOT NULL,
  PRIMARY KEY (user_id, role_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE web_session (
  id         VARCHAR(64) PRIMARY KEY,     -- refresh token
  user_id    BIGINT NOT NULL,
  expires_at DATETIME,
  created_at DATETIME DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE web_audit_log (
  id            BIGINT PRIMARY KEY AUTO_INCREMENT,
  enterprise_id BIGINT NULL,
  user_id       BIGINT,
  action       VARCHAR(64),
  target_table  VARCHAR(64),
  target_id     VARCHAR(64),
  detail        TEXT,
  created_at    DATETIME DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
```

### 9.3 `fx_account` 扩展建议（坐席 Web 登录）
- 若 `fx_account` 无 Web 安全密码哈希，建议新增 `web_password VARCHAR(128)`（bcrypt）列，由管理员在创建坐席时设置，或在坐席首次 Web 登录时引导设置。
- 组长标识复用 `fx_account` 现有类型字段或新增 `is_leader TINYINT`；其 Web 角色映射为 `GROUP_LEAD`。

### 9.4 租户隔离
- 所有业务查询以 `enterprise_id` 为硬过滤条件（在 DAO/拦截器层统一注入）。
- 运维管理员（`enterprise_id IS NULL`）可跨企业，通过 `targetEnterpriseId` 参数指定。

---

## 10. 部署方案

### 10.1 新增容器
| 容器 | 镜像 | 内容 |
|---|---|---|
| `fx-web` | Node + NestJS | 业务 API + WebSocket |
| `fx-web-admin` | nginx + 静态包 | 托管 Vue 产物并反代 `/api` 到 `fx-web` |

### 10.2 融入现有 Docker 栈
- 延续现有风格：`--network host`、阿里云 `registry.cn-hangzhou.aliyuncs.com/fx_app` 仓库、配置走 `*_docker_config` 的 env 模式（见 `FxWeb/docker/`）。
- 依赖复用栈内服务：`fx-web` 直连 MySQL(3306) / Redis(9900) / RabbitMQ(5672)。
- nginx 反代天然解决跨域（同源 `/` 与 `/api`）。

### 10.3 工程目录（`FxWeb/`）
```
FxWeb/
├── backend/            # Python FastAPI 后端（详见 §16.2）
├── frontend/           # React + Ant Design 前端（详见 §16.3）
├── docker-compose.yml  # fxweb-backend + fxweb-frontend（host 网络）
├── deploy.sh           # 一键部署：拉取代码→构建→重启
├── .env / .env.example # 数据库/Redis/RabbitMQ/ESL/JWT 配置
└── frontend/README.md  # 前端默认模板（未定制）
```
> 本 PRD 文档统一放在仓库根目录 `docs/PRD.md`。

---

## 11. MVP 功能清单（首期范围）

**A. 企业管理后台**
- 平台/租户：运维建超级企业、子企业；企业配置与配额（`fx_enterprise_config`）
- 组织：班组（`fx_group`）、坐席（`fx_account`）增删改查、状态配置（`fx_account_state_config`）
- 通信资源：网关（`fx_gateway`）、SIP/外线号码（`fx_sip_phone`/`fx_pstn_phone`/`fx_external_number`）、并发（`fx_gateway_concurrency`）
- 话术/IVR：话术流（`fx_word_flow/stage/event`）、话术分类（`fx_word_class`）、话术语音（`fx_word_voice`）可视化编辑
- 策略：工作时段（`fx_day_work_time`）、防骚扰（`fx_anti_harass`）、黑名单（呼入/呼出）
- 系统：RBAC 角色权限、操作审计

**B. 坐席工作台**
- 登录与状态（示闲/示忙/小休/通话中，基于 `fx_account_realtime_state`）
- 来电弹屏（客户信息 + 历史 + 话术提示）
- 呼叫控制（接听/挂断/转接/保持/三方）
- 话术辅助（按节点推送、记录交互）
- 通话记录与回访（`fx_session_record/detail`）

**C. 实时监控**
- 坐席实时态看板（按企业/班组、状态分布）
- 实时呼叫量/队列（WebSocket）
- 班组监控（班长监听/强插/抢接）
- 异常告警

---

## 12. 非功能需求（Q13=A）

| 维度 | 指标 |
|---|---|
| 性能 | 单租户支撑 ≥500 并发坐席；监控端到端延迟 <2s；API P95 <300ms |
| 安全 | HTTPS + JWT；密码 bcrypt；RBAC 最小权限；操作审计；敏感数据脱敏（手机号/密码） |
| 可用性 | Web 服务无状态、可水平扩容；依赖现有 MySQL/Redis/RabbitMQ 高可用 |
| 兼容性 | Chrome / Edge 最新版 |

---

## 13. 路线图

| 阶段 | 内容 |
|---|---|
| **P0 基础设施** | NestJS+Vue 脚手架、JWT 鉴权、RBAC、接入 MySQL/Redis/RabbitMQ、WebSocket 网关、FxWeb Docker 化 |
| **P1 企业管理后台** | 配置类全量（组织/资源/话术/策略/RBAC/审计） |
| **P2 坐席工作台** | 登录、状态、弹屏、呼叫控制、话术辅助、记录 |
| **P3 实时监控大屏** | WebSocket 实时态、班组监控、告警 |
| **P4（二期）** | 报表统计、质检录音、AI 辅助（对接 NLPS / mod_unimrcp） |

---

## 14. 风险与对策汇总

| 风险 | 对策 |
|---|---|
| Web 与 C 双写同一批表导致不一致 | 明确"配置类表 Web 写 / 实时类表 C 写"，Web 只读实时表；统一变更经 MQ 通知 |
| 配置改后 C 未即时生效 | `fx.web.config.updated` MQ 主题 + 界面"已生效/待生效"状态 |
| 坐席 Web 登录无安全密码 | `fx_account` 增 `web_password`（bcrypt） |
| 实时事件丢失 | RabbitMQ 事件为主 + 定时轮询 `fx_account_realtime_state` 兜底 |
| 仓库含硬编码口令 | 沿用 `.gitignore` 不入库 `.env`/证书；建议仓库私有、生产换强口令 |

---

## 15. 附录

### 15.1 现有 C 微服务（供 Web 团队参考，不直接调用）
PXMS / RAMS / ACMS / CCMS / ECMS / GCMS / PCMS / CIMS / VCMS / NLPS / DBMS。

### 15.2 关键端口
SIP 内部 `9060` / 外部 `9080`；MySQL `3306`；Redis `9900`；RabbitMQ `5672` / 管理 `15672`。

### 15.3 术语对照
- MCCP：Media Call Control Process（FreeSWITCH 定制呼叫处理层）
- FxAPI：现有 C 微服务集合（Apache2 模块暴露 HTTP）
- 话术：`fx_word_*` 话术流引擎

---

## 16. 工程现状分析（FxWeb 实际实现）

> 本节基于仓库内 `FxWeb/` 目录的真实代码整理（非规划）。该工程为前期已开发的呼叫中心前后端，技术栈与第 5 节规划不同，但与现有 FreeSWITCH / FxApp 体系深度集成。

### 16.1 技术栈（实际）
- **后端**：Python 3.11 + FastAPI 0.109 + Uvicorn；数据层 `mysql-connector-python`；消息 `pika`（RabbitMQ）；缓存 `redis-py`；鉴权 `python-jose` + `passlib`(bcrypt)；配置 `python-dotenv`。
- **前端**：React 19 + TypeScript + Vite 8 + Ant Design 6 + react-router-dom 7 + axios；**JsSIP 3.13.8**（浏览器 WebRTC 软电话）。
- **部署**：Docker Compose —— 后端 `fxweb-backend`（端口 8000）；前端 `fxweb-frontend`（nginx 托管 + 容器内生成自签 SSL，暴露 80/443）；两者均 `network_mode: host`。

### 16.2 后端结构（`FxWeb/backend/`）
- 入口 `main.py`：FastAPI 应用，CORS `*`，Swagger `/docs`，健康检查 `/api/health`。
- 路由（`routers/`，统一前缀 `/api`）：
  - `auth` 登录 / 当前用户
  - `super_enterprises` / `enterprises` 超级企业 / 子企业管理（含 config KV）
  - `accounts` / `groups` 坐席 / 班组（含实时态 `states`、状态配置 `state-configs`）
  - `external_numbers` 外线号码
  - `gateways` 网关（含 `control` → 发 Gateway-Control 消息）
  - `calls` 呼叫控制（callin / callout / control / media / play / record / dtmf → RabbitMQ）
  - `ivr` IVR 配置（读 / 写 `FxApp/IVR` 目录下的 txt/json 文件）
  - `cdr` 通话记录（表 **`cdr_records`**）
  - `freeswitch` 动态目录（`mod_xml_curl`：返回 `fx_mccp_account` 的目录 XML）
  - `system` 模块状态（docker inspect 探测 `acms-0`… 等容器）/ 健康检查 / 系统信息
- 服务（`services/`）：`database`（直连 `fx_dev_db` **与 `freeswitch` 库**）、`rabbitmq`（按 FxApp 私有协议发消息）、`redis_service`、`auth`（JWT 签发 / 校验）。
- **关键集成**：账号增删改时同步写 `freeswitch.fx_mccp_account`，使 FreeSWITCH 通过 `mod_xml_curl` 能拉到账号密码完成注册鉴权。

### 16.3 前端结构（`FxWeb/frontend/`）
- 路由（react-router-dom）：`/login` + 受保护布局 `AppLayout` 下的 `/`(Dashboard)、`/super-enterprises`、`/enterprises`、`/external-numbers`、`/accounts`、`/groups`、`/calls`、`/ivr`、`/gateways`、`/cdr`、`/modules`、`/sip-phone`、`/crm`。
- `services/api.ts`：axios 实例，统一 `Bearer` 注入与 401 跳转；按模块封装 API。
- `services/sipService.ts`：**JsSIP WebRTC 软电话** —— 浏览器经 WebSocket 注册到 FreeSWITCH（SIP-over-WS），实现呼出 / 接听 / 保持 / 静音 / DTMF / IM；远端音频流通过 `ontrack` + `getReceivers` 绑定（含针对新版 Chrome/Edge 的 `peerstream` 修复）。
- 页面覆盖：登录、系统监控 Dashboard、企业管理后台（组织 / 资源 / 网关 / 外线）、IVR 配置、呼叫管理、CDR、模块状态、SIP 软电话、CRM。

### 16.4 鉴权模型（实际）
- 系统管理员：硬编码默认账号 `admin/admin123`，`seid=eid=uid=0`，角色 `super_admin`。
- 企业 / 坐席登录：以 `identifier`（app_id 或外线号码）定位企业，再用 `number+password` 查 `fx_account`。
- 角色由 `fx_account.attribute` 派生：`1`=企业管理员、`2`=质检(inspector)、`0`=坐席(agent)。
- JWT（HS256，默认 480 分钟）载荷含 `seid/eid/uid/role/name`。**未实现第 9 节规划的 `web_user` / RBAC 权限表**。

### 16.5 与现有系统的集成（实际）
- **MySQL**：`fx_dev_db` 业务表（读写）+ `freeswitch.fx_mccp_account`（账号同步），后端用 root 账号同时访问两个库。
- **RabbitMQ**：以 **FxApp 私有协议**（`Msg-Name/Msg-Addr/Call-Conf/Channel-Name/Channel-Uuid`）发送 `Call-*` / `Media-*` / `Play-*` / `Record-*` / `Dtmf-*` / `Gateway-Control` 消息（exchange/queue 默认 `G_FSC_0`）。
- **FreeSWITCH**：① 后端作 `mod_xml_curl` 动态目录服务；② 前端 JsSIP 经 WS 直连 FreeSWITCH 注册 / 通话；③ ESL（`127.0.0.1:8021`，口令 `ClueCon`）已配置待用。
- **Redis**：连接已配置（端口 9900），`redis_service` 提供健康检查，呼叫态缓存尚未深度使用。
- **IVR**：`FxApp/IVR` 目录以只读卷挂载到后端 `/app/ivr_configs`，IVR 以**文件**形式管理（**非 `fx_word_*` 表**）。
- **监控**：`system/modules` 通过 `docker inspect` 探测 FxApp 微服务容器状态。

### 16.6 部署（实际）
- `docker-compose.yml`：`fxweb-backend`（构建 `./backend`，`env_file .env`，挂载 `../FxApp/IVR` 只读）、`fxweb-frontend`（nginx，80/443，自签证书）；均 `network_mode: host`。
- `deploy.sh`：到 `/home/fxapp/FxWeb` 拉取代码 → 构建镜像 → `docker compose up -d` → 健康检查；提示默认账号 `admin/admin123`，登录填 `seid=1, eid=0`。
- ⚠️ `deploy.sh` 使用 `git pull origin master`，而本仓库主分支为 `main`，部署前需对齐分支名，否则拉取失败。

### 16.7 功能覆盖对照（实际 vs MVP）
| MVP 模块 | 实际实现情况 |
|---|---|
| 企业管理后台（组织 / 资源 / 话术 / 策略 / RBAC） | ✅ 组织(账号/班组)、资源(网关/外线)已实现；⚠️ 话术以 IVR **文件**实现（非 `fx_word_*`）；❌ 策略(工作时段/黑名单)、RBAC 权限表未实现 |
| 坐席工作台 | ✅ 登录、呼叫管理(Calls)、SIP 软电话(SipPhone)、CRM 已实现；⚠️ 坐席实时态为 `/accounts/states` **REST 轮询**（非 WebSocket） |
| 实时监控 | ⚠️ Dashboard 仅做系统 / 模块 / 依赖健康检查与快捷入口；坐席实时态看板、班组监听 / 强插未实现 |
| 二期（报表 / 质检 / AI） | ⚠️ CDR 已实现；质检 / AI 未实现 |

### 16.8 已知风险与待办（基于代码）
- **安全**：默认口令 `admin/admin123`、JWT 默认弱密钥、`.env` 含明文口令、后端用 root 直连 `freeswitch` 库、CORS `*`。生产前必须整改（见第 14 节）。
  - **代码层已整改**：超级管理员默认口令改为环境变量 `FX_DEFAULT_ADMIN_PASSWORD` 驱动（未设置回退 `admin123` 并告警）；JWT 密钥改为环境变量 `JWT_SECRET_KEY` 驱动（未设置自动生成临时随机密钥并告警）；`FxWeb/.env` 已加入 `.gitignore`；`deploy.sh` 默认分支已修正为 `main`，且首次部署自动生成随机 `JWT_SECRET_KEY` 与 `FX_DEFAULT_ADMIN_PASSWORD` 并打印保存。`FxWeb/.env` 仍含明文口令，需在目标机限制文件权限（见第 14 节）。
- **一致性**：后端直写 `fx_dev_db` 与 `freeswitch.fx_mccp_account` 两套库，无跨库事务；配置变更未走统一的"通知 C 重载"消息，FreeSWITCH 侧生效依赖目录缓存刷新。
- **实时性**：监控与坐席态为 REST 轮询，未用 WebSocket / 事件订阅，大规模坐席下性能与时效性受限。
- **规划对齐**：技术栈（Python/React vs NestJS/Vue）、目录命名（backend/frontend vs web-backend/web-admin）、鉴权模型（硬编码+attribute vs web_user/RBAC）需与第 5/6/9 节对齐，或反向更新 PRD。

---

## 17. 与 PRD 规划的差异

| 维度 | PRD 规划 | 实际实现（FxWeb） | 影响 / 建议 |
|---|---|---|---|
| 后端语言 | Node.js + NestJS | **Python + FastAPI** | 需统一：要么 PRD 改为 Python，要么工程迁移至 NestJS |
| 前端框架 | Vue 3 + Element Plus | **React 19 + Ant Design** | 同上，统一技术路线 |
| 目录命名 | web-backend / web-admin | **backend / frontend** | 统一命名约定 |
| 鉴权 / RBAC | web_user + web_role / permission 表 | 硬编码 admin + `fx_account.attribute` 派生角色 | 补齐 RBAC 表与权限点，或更新 PRD |
| IVR 存储 | `fx_word_*` 表 | `FxApp/IVR` **文件**（txt/json） | 明确 IVR 单一数据源 |
| CDR 表 | `fx_session_record` | **`cdr_records`** | 对齐表名 |
| 实时通信 | WebSocket + MQ 订阅 | **REST 轮询**（无 WS） | 评估是否需要升级为 WS / 事件 |
| 坐席通话 | 经 C 服务端控制 | **JsSIP 浏览器 WebRTC 直连 FreeSWITCH** | 新增能力，需补充到架构图 |
| 账号同步 | 未明确 | 直写 `freeswitch.fx_mccp_account` + `mod_xml_curl` | 新增集成点，需文档化 |
| 跨库访问 | 仅 `fx_dev_db` | 同时写 `fx_dev_db` 与 `freeswitch` 库（root） | 收敛权限，避免后端持有 freeswitch 库 root |
