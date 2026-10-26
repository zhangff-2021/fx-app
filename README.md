# FX 呼叫中心平台（FxDev）

> 基于 **FreeSWITCH** 的呼叫中心 / 计算机电话集成（CTI）平台，包含自研 C 语言微服务应用层、IVR 流程引擎，以及完整的 Docker 化部署与运维体系。

---

## 项目简介

FX（FxDev）是一套面向呼叫中心场景的统一通信平台。它以开源电话引擎 **FreeSWITCH 1.6.19** 作为媒体 / SIP 核心（MCCP 呼叫处理层），在其之上构建了一套以 C 语言实现的微服务业务层（FxAPI），并通过 Docker 将应用、电话核心与基础设施（MySQL / Redis / RabbitMQ / Apache2）容器化部署。

平台能力覆盖：SIP 语音接入、IVR 语音导航（含 AI 机器人 IVR）、呼叫控制、媒体流处理、外呼（含预测式外呼）、坐席 / 企业管理，以及基于 RabbitMQ 的事件与消息总线。

## 特性

- 基于 FreeSWITCH 1.6.19 的 SIP / 媒体核心，支持自定义模块（`mod_ai_stream`、`mod_unimrcp` ASR/TTS、`mod_amqp` 事件总线、`mod_sofia` 等）
- C 语言微服务架构，模块化业务组件（账号、呼叫中心、企业、网关、媒体、客户、语音、NLP 等）
- 文本化 / 结构化 IVR 流程定义（JSON + XML），支持 DTMF、ASR、语音分支
- Apache2 + 自研 FxAPI 模块提供 HTTP 接口
- 基于 Docker 的整套运行时（应用、电话核心、数据库、缓存、消息队列）与构建编排（`fxTools.sh`）
- 通过 RabbitMQ 解耦各微服务，MySQL 持久化业务数据，Redis 缓存

## 系统架构

```mermaid
graph TD
    SIP[SIP 终端 / 网关 / 运营商]
    FS[FreeSWITCH 1.6.19<br/>MCCP 呼叫处理层]
    API[Apache2 + FxAPI 模块]
    SVC[微服务集群<br/>PXMS/RAMS/ACMS/CCMS/ECMS/<br/>GCMS/PCMS/CIMS/VCMS/NLPS/DBMS]
    MQ[RabbitMQ 3.8.9 消息总线]
    DB[(MySQL 5.7 业务库)]
    RD[(Redis 4.0.0:9900 缓存)]

    SIP -->|SIP/RTP| FS
    FS -->|AMQP 事件| MQ
    FS -->|HTTP/ESL| API
    API --> SVC
    SVC --> MQ
    SVC --> DB
    SVC --> RD
    SVC -->|AI/ASR/TTS| FS
```

## 目录结构

```
fx-app/
├── FxApp/          # 应用层：C 微服务(FxAPI)、IVR 流程、测试脚本、Docker 镜像
│   ├── API/        # FxAPI 源码（Fxapi 微服务 + common 基础库 + 3rd-Party 依赖*）
│   ├── IVR/        # IVR 流程定义（JSON/XML）
│   ├── script/     # Python 测试 / 客户端脚本（RabbitMQ 客户端）
│   ├── package/    # 容器内预置共享库
│   └── *_docker*   # fx-app / fx-apache2 镜像构建与启停脚本
├── FxPbx/          # 电话核心：FreeSWITCH 定制 + MCCP 层
│   ├── freeswitch-1.6.19/  # FreeSWITCH 源码（第三方*，见 .gitignore）
│   ├── fs/         # FS 配置（sip_profiles/dialplan/directory）与源码包
│   ├── package/    # FS 运行期打包（配置、守护脚本、共享库）
│   └── freeswitch_docker*  # FreeSWITCH 镜像构建与启停
├── FxDocker/       # 基础设施与构建层
│   ├── fxTools.sh  # 顶层构建/安装编排（app/api/pbx）
│   ├── database/   # MySQL 初始化 schema（fx_dev_db.sql, 37 张表）
│   ├── mysql/ redis/ rabbitmq/  # 基础设施工镜像
│   └── code/       # 各组件的容器化编译环境
└── FxScripts/      # 部署 / 运维层（install.sh 安装到 /usr/local/FxDev）
    ├── scripts/    # 服务构建/启动/停止脚本集合
    └── scripts_version.txt  # 脚本包版本
```

> `*` 标记目录为第三方源码，未纳入版本库（见 `.gitignore`），由构建脚本 `fxTools.sh` 在编译阶段拉取。

## 技术栈

| 层 | 技术 |
|---|---|
| 电话核心 | FreeSWITCH 1.6.19（C），自定义模块 `mod_ai_stream` / `mod_unimrcp` / `mod_amqp` / `mod_sofia` |
| 应用 | C（微服务），Apache2 + 自研 FxAPI 模块 |
| 接口 / 协议 | SIP（内部 `9060` / 外部 `9080`），HTTP，AMQP，ESL |
| 消息总线 | RabbitMQ 3.8.9（management 插件） |
| 数据库 | MySQL 5.7 |
| 缓存 | Redis 4.0.0（端口 `9900`，256 库） |
| 部署 | Docker（`centos:7.4` / `ubuntu apache2:2.4`），`--network host` 编排 |
| 脚本 / 测试 | Bash，Python（`pika` / RabbitMQ 客户端） |
| 镜像仓库 | 阿里云 `registry.cn-hangzhou.aliyuncs.com/fx_app`、`fx_pbx` |

## 快速开始

### 1. 构建（通过构建编排脚本）

```bash
# 在 FxDocker 目录下，构建 app / api / pbx 模块
bash FxDocker/fxTools.sh -a build -m app
bash FxDocker/fxTools.sh -a build -m api
bash FxDocker/fxTools.sh -a build -m pbx

# 或直接在各目录使用 docker 构建脚本
bash FxApp/app_docker_build.sh <revision>
bash FxPbx/freeswitch_docker_build.sh <revision>
```

### 2. 初始化数据库

```bash
# 在 FxDocker/database 下执行 fx_dev_db.sql 初始化 37 张业务表
mysql -uroot -p < FxDocker/database/fx_dev_db.sql
```

### 3. 启动各服务

```bash
# 应用层（11 个微服务容器：dbms/pxms/rams/acms/ccms/ecms/gcms/pcms/cims/vcms/nlps-0）
bash FxApp/app_docker_start.sh
bash FxApp/apache2_docker_start.sh

# 电话核心（FreeSWITCH / MCCP）
bash FxPbx/freeswitch_docker_start.sh

# 基础设施（mysql / redis / rabbitmq）
bash FxDocker/mysql/*_docker_start.sh
bash FxDocker/redis/*_docker_start.sh
bash FxDocker/rabbitmq/*_docker_start.sh
```

### 4. 停止

```bash
bash FxApp/app_docker_stop.sh
bash FxPbx/freeswitch_docker_stop.sh
```

详细步骤见各子目录的 `README` 与 `fxTools.sh`。

## 模块说明

### FxApp（应用层）
C 语言实现的微服务集合，经 Apache2 + FxAPI 模块对外提供 HTTP 接口。核心业务模块（按命名推断）包括：

- **PXMS / PCMS**：外呼 / 预测式外呼管理
- **RAMS**：资源 / 路由管理
- **ACMS**：账户 / 鉴权管理
- **CCMS**：呼叫中心管理
- **ECMS**：企业管理
- **GCMS**：网关 / 计费管理
- **CIMS**：客户信息管理
- **VCMS**：语音 / 媒体管理
- **NLPS**：自然语言处理 / AI 服务
- **DBMS**：数据库 / 数据管理

`IVR/` 目录包含机器人 IVR 流程（`ai_ivr.txt`）及多套语音导航流程（来电、满意度调查、预测外呼等），支持 DTMF 与 ASR。`script/` 下为 Python 编写的 RabbitMQ 测试客户端，用于验证呼叫 / 媒体 / 网关 / ASR 等消息链路。

### FxPbx（电话核心）
基于 FreeSWITCH 1.6.19 定制，构成 MCCP（Media Call Control Process）呼叫处理层，容器名 `mccp-0`。内置自定义模块实现 AI 音频流、ASR/TTS（UniMRCP）、RabbitMQ 事件上报（AMQP）等。`fs/` 提供完整 SIP profile、dialplan、directory 配置；`package/` 为运行期打包（配置、守护脚本 `fs_start.sh` / `fs_keepalive.sh` / `fs_wrapper.sh`、共享库）。

### FxDocker（基础设施与构建）
提供 MySQL / Redis / RabbitMQ / Apache2 基础设施镜像，以及 `code/` 下的容器化编译环境；`fxTools.sh` 负责从源码克隆、编译（`make -f Makefile.Fxapi`）、打 Docker 镜像并推送至阿里云仓库。

### FxScripts（部署运维）
`install.sh` 将运维脚本安装到宿主机的 `/usr/local/FxDev/scripts`，并创建 `log/`、`comm/api/`、`comm/nlp/` 等运行时目录；`scripts/` 下按服务拆分构建 / 启停脚本。`scripts_version.txt` 记录脚本包版本（如 `version: 98537`，`2024-05-29`）。

## 配置说明

- 运行期环境变量见各 `*_docker_config` 文件（数据库连接、Redis、RabbitMQ 地址及 PXMS / MCCP / RCMS 等组件地址）。
- FreeSWITCH 运行参数（SIP 端口、ODBC DSN、RabbitMQ 等）通过 `FxPbx/package/start.sh` 注入 `sip_profiles` 与 `db.conf.xml`。
- 默认端口：SIP 内部 `9060` / 外部 `9080`；Redis `9900`；MySQL `3306`；RabbitMQ `5672` / 管理 `15672`。

## ⚠️ 安全提示

仓库中的部分脚本与配置文件**硬编码了开发与测试用口令**（如 MySQL `fxPbx_2019`、RabbitMQ `test` / `jackFx_2019`、Redis `fxPbx_2019`）以及 ODBC DSN 等信息。

- 将这些凭据推送至公开仓库存在泄露风险，**建议将仓库设为私有**，或在公开前移除 / 替换为占位符。
- 生产环境请使用独立、强口令，并避免将密钥 / 证书（`*.pem` / `*.key`）提交到版本库（已被 `.gitignore` 忽略）。

## 许可证

未明确声明。请参见仓库内各第三方组件（FreeSWITCH、curl、OpenSSL 等）各自的许可证。
