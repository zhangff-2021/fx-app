from pydantic import BaseModel, Field
from typing import Optional
from enum import Enum


# ---- Call Models ----
class CallDirection(str, Enum):
    INBOUND = "inbound"
    OUTBOUND = "outbound"


class CallInRequest(BaseModel):
    channel_name: str = Field(..., description="Channel name, e.g. 100000@58.240.254.106:25608")
    channel_uuid: str = Field(..., description="Channel UUID")
    invite_contact: str = Field(..., description="Invite contact SIP URI")
    invite_from_uri: str = Field(..., description="Invite from URI")
    invite_from_display: str = Field(default="displayname", description="Display name")
    invite_route_uri: str = Field(..., description="Invite route URI")
    msg_key: str = Field(default="", description="Message key / conference ID")
    src_mq_id: str = Field(default="G_CAP_0:G_CAP_0", description="Source MQ ID")


class CallOutRequest(BaseModel):
    channel_name: str
    channel_uuid: str
    invite_contact: str
    invite_from_uri: str
    invite_from_display: str = "displayname"
    invite_route_uri: str
    msg_key: str = ""
    src_mq_id: str = "G_CAP_0:G_CAP_0"


class CallControlRequest(BaseModel):
    channel_name: str
    channel_uuid: str
    control_act: str = Field(..., description="Control action, e.g. SIP URI to transfer")
    msg_key: str = ""
    src_mq_id: str = "G_CAP_0:G_CAP_0"


# ---- Media Models ----
class MediaControlRequest(BaseModel):
    channel_name: str
    channel_uuid: str
    control_act: str = Field(..., description="Media control action")
    peer_uuid: str = Field(default="", description="Peer UUID for mix/record")
    msg_key: str = ""
    src_mq_id: str = "G_CAP_0:G_CAP_0"


class PlayControlRequest(BaseModel):
    channel_name: str
    channel_uuid: str
    file_path: str = Field(..., description="Audio file path to play")
    msg_key: str = ""
    src_mq_id: str = "G_CAP_0:G_CAP_0"


class RecordControlRequest(BaseModel):
    channel_name: str
    channel_uuid: str
    record_path: str = Field(..., description="Recording file path")
    action: str = Field(default="start", description="start/stop")
    msg_key: str = ""
    src_mq_id: str = "G_CAP_0:G_CAP_0"


# ---- DTMF Models ----
class DtmfControlRequest(BaseModel):
    channel_name: str
    channel_uuid: str
    control_act: str = Field(..., description="DTMF action")
    msg_key: str = ""
    src_mq_id: str = "G_CAP_0:G_CAP_0"


# ---- Gateway Models ----
class GatewayRequest(BaseModel):
    model_config = {"populate_by_name": True}

    gateway_name: str
    gateway_ip: str
    gateway_port: int = 9080
    transport: str = "udp"
    register_flag: bool = Field(default=True, alias="register")


class GatewayControlRequest(BaseModel):
    gateway_name: str
    action: str = Field(..., description="start/stop/restart/delete")


# ---- IVR Models ----
class IVRNode(BaseModel):
    action: str
    label: str
    name: str
    parm: Optional[dict] = None
    event: Optional[dict] = None


class IVRConfig(BaseModel):
    name: str
    nodetree: list[IVRNode]


class IVRUpdateRequest(BaseModel):
    name: Optional[str] = None
    nodetree: Optional[list[IVRNode]] = None


# ---- System Models ----
class ModuleStatus(BaseModel):
    name: str
    container_name: str
    status: str
    description: str


class SystemInfo(BaseModel):
    version: str
    uptime: str
    modules: list[ModuleStatus]


# ---- CDR Models ----
class CDRRecord(BaseModel):
    id: int
    call_id: str
    caller: str
    callee: str
    start_time: str
    end_time: Optional[str] = None
    duration: int = 0
    status: str
    direction: str


# ---- Auth Models ----
class LoginRequest(BaseModel):
    identifier: str = Field("", description="企业标识 (appId 或外线号码), 系统管理员可不填")
    username: str = Field(..., description="账号")
    password: str = Field(..., description="密码")


class LoginResponse(BaseModel):
    access_token: str
    token_type: str = "bearer"
    user: dict


class UserInfo(BaseModel):
    seid: int
    eid: int
    uid: int
    name: str
    role: str


# ---- Super Enterprise Models ----
class SuperEnterpriseCreate(BaseModel):
    name: str = Field(..., max_length=63, description="Super enterprise name")


class SuperEnterpriseUpdate(BaseModel):
    name: Optional[str] = None
    status: Optional[int] = None


class SuperEnterpriseConfigSet(BaseModel):
    key: str
    value: str
    description: str = ""


# ---- Enterprise Models ----
class EnterpriseCreate(BaseModel):
    seid: int = Field(..., description="Super enterprise ID")
    name: str = Field(..., max_length=63)
    app_id: str = Field(..., max_length=63)
    app_token: str = Field(..., max_length=63)
    app_name: str = Field(..., max_length=63)


class EnterpriseUpdate(BaseModel):
    name: Optional[str] = None
    app_id: Optional[str] = None
    app_token: Optional[str] = None
    app_name: Optional[str] = None
    app_type: Optional[int] = None
    app_industry: Optional[int] = None
    app_callback_url: Optional[str] = None
    status: Optional[int] = None


class EnterpriseConfigSet(BaseModel):
    key: str
    value: str
    description: str = ""


class EnterpriseAdminSet(BaseModel):
    number: str = Field(..., max_length=63, description="管理员账号")
    password: str = Field(..., max_length=63, description="管理员密码")
    name: str = Field("企业管理员", max_length=127, description="管理员姓名")


# ---- Account (Seat) Models ----
class AccountCreate(BaseModel):
    name: str = Field(..., max_length=127)
    number: str = Field(..., max_length=63)
    password: str = Field(..., max_length=63)
    work_number: str = ""
    attribute: int = Field(0, description="0-normal, 1-supervisor, 2-inspector")
    mode: int = Field(0, description="0-SIP, 1-API, 2-mobile")


class AccountUpdate(BaseModel):
    name: Optional[str] = None
    number: Optional[str] = None
    password: Optional[str] = None
    work_number: Optional[str] = None
    duty: Optional[str] = None
    address: Optional[str] = None
    email: Optional[str] = None
    mobile: Optional[str] = None
    attribute: Optional[int] = None
    mode: Optional[int] = None
    device_type: Optional[int] = None
    device_number: Optional[str] = None
    disabled: Optional[int] = None


# ---- Group Models ----
class GroupCreate(BaseModel):
    name: str = Field(..., max_length=50)
    parent_id: int = 0
    group_type: int = 0
    seat_policy: int = Field(0, description="0-longest idle, 1-random, 2-round robin")


class GroupUpdate(BaseModel):
    name: Optional[str] = None
    parent_id: Optional[int] = None
    group_type: Optional[int] = None
    seat_policy: Optional[int] = None
    flow_number: Optional[int] = None
    flow_timeout: Optional[int] = None
    vip_priority: Optional[int] = None


class GroupMemberAdd(BaseModel):
    uid: int
    role: int = Field(0, description="0-normal, 1-group owner, 2-admin")


# ---- External Number Models ----
class ExternalNumberCreate(BaseModel):
    eid: int = Field(..., description="Enterprise ID")
    pub_name: str = Field(..., max_length=63, description="外线名称")
    pub_number: str = Field(..., max_length=63, description="外线号码")
    area_code: Optional[str] = Field(None, max_length=63)
    city: Optional[str] = Field(None, max_length=63)
    username: Optional[str] = Field(None, max_length=255)
    password: Optional[str] = Field(None, max_length=255)
    realm: Optional[str] = Field(None, max_length=255)
    from_user: Optional[str] = Field(None, max_length=255)
    from_domain: Optional[str] = Field(None, max_length=255)
    extension: Optional[str] = Field(None, max_length=255)
    proxy: Optional[str] = Field(None, max_length=255)
    register_proxy: Optional[str] = Field(None, max_length=255)
    expire_seconds: int = 900
    register: int = Field(0, description="0-否 1-是")
    register_transport: Optional[str] = Field(None, max_length=255)
    retry_seconds: int = 60
    caller_id_in_from: int = 0
    contact_params: Optional[str] = Field(None, max_length=255)
    extension_in_contact: int = 0
    ping: int = 0
    max_incall: int = 99
    max_outcall: int = 99
    max_call: int = 99
    mode_type: int = Field(1, description="1-regs, 2-sip trunk, 3-recvRegs")
    dtmf_type: int = Field(1, description="0-rfc2833, 1-inband")
    type: int = Field(0, description="0-总机, 1-直线, 2-会议")
    call_permission: int = Field(2, description="0-无, 1-国内, 2-本地, 3-国际")
    change_flag: int = 0
    attribute: int = Field(0, description="0-普通, 1-中继专用, 2-坐席专用")
    is_allow_outcall: int = Field(1, description="0-否, 1-是")
    status: int = Field(0, description="0-正常, 1-暂停, 2-寻呼, 3-用户暂停")
    disabled: int = Field(0, description="0-否, 1-是")
    ivr_flow_id: int = 0
    restrict_number: int = 0
    restrict_time: int = 0
    restrict_realnumber: int = 0
    restrict_realtime: int = 0


class ExternalNumberUpdate(BaseModel):
    pub_name: Optional[str] = None
    pub_number: Optional[str] = None
    area_code: Optional[str] = None
    city: Optional[str] = None
    username: Optional[str] = None
    password: Optional[str] = None
    realm: Optional[str] = None
    from_user: Optional[str] = None
    from_domain: Optional[str] = None
    extension: Optional[str] = None
    proxy: Optional[str] = None
    register_proxy: Optional[str] = None
    expire_seconds: Optional[int] = None
    register: Optional[int] = None
    register_transport: Optional[str] = None
    retry_seconds: Optional[int] = None
    caller_id_in_from: Optional[int] = None
    contact_params: Optional[str] = None
    extension_in_contact: Optional[int] = None
    ping: Optional[int] = None
    max_incall: Optional[int] = None
    max_outcall: Optional[int] = None
    max_call: Optional[int] = None
    mode_type: Optional[int] = None
    dtmf_type: Optional[int] = None
    type: Optional[int] = None
    call_permission: Optional[int] = None
    change_flag: Optional[int] = None
    attribute: Optional[int] = None
    is_allow_outcall: Optional[int] = None
    status: Optional[int] = None
    disabled: Optional[int] = None
    ivr_flow_id: Optional[int] = None
    restrict_number: Optional[int] = None
    restrict_time: Optional[int] = None
    restrict_realnumber: Optional[int] = None
    restrict_realtime: Optional[int] = None


# ---- Common ----
class APIResponse(BaseModel):
    code: int = 0
    message: str = "success"
    data: Optional[dict | list] = None


class ErrorResponse(BaseModel):
    code: int
    message: str
    detail: Optional[str] = None
