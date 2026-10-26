import logging
import os
from fastapi import APIRouter, Depends, HTTPException, status

from models.schemas import LoginRequest, LoginResponse, APIResponse
from services.auth import verify_password, create_access_token, get_current_user, hash_password
from services.database import database_service

logger = logging.getLogger(__name__)

router = APIRouter(prefix="/api/auth", tags=["Auth"])

# 超级管理员默认口令由环境变量 FX_DEFAULT_ADMIN_PASSWORD 注入。
# 未设置时回退为弱默认值 admin123（仅限本地开发/演示）；生产环境必须在 .env 覆盖。
DEFAULT_SUPER_ADMIN_PASSWORD = os.getenv("FX_DEFAULT_ADMIN_PASSWORD", "admin123")
if DEFAULT_SUPER_ADMIN_PASSWORD == "admin123":
    logger.warning(
        "超级管理员默认口令为弱口令 admin123，请通过环境变量 FX_DEFAULT_ADMIN_PASSWORD 在 .env 中修改。"
    )
DEFAULT_SUPER_ADMIN = {
    "username": "admin",
    "password_hash": hash_password(DEFAULT_SUPER_ADMIN_PASSWORD),
    "name": "Super Admin",
    "seid": 0,
    "eid": 0,
    "uid": 0,
    "role": "super_admin",
}


@router.post("/login", response_model=APIResponse)
async def login(req: LoginRequest):
    """Authenticate user and return JWT token."""
    # System admin login: no identifier needed
    if not req.identifier or req.identifier.strip() == "":
        if req.username == DEFAULT_SUPER_ADMIN["username"]:
            if verify_password(req.password, DEFAULT_SUPER_ADMIN["password_hash"]):
                user_info = {"seid": 0, "eid": 0, "uid": 0,
                             "name": DEFAULT_SUPER_ADMIN["name"], "role": "super_admin"}
                token = create_access_token(user_info)
                return APIResponse(code=0, message="success", data={
                    "access_token": token, "token_type": "bearer", "user": user_info,
                })
            raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="密码错误")
        raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED,
                            detail="系统管理员需填写企业标识")

    # Resolve enterprise by appId or external number
    enterprise = database_service.resolve_enterprise_identifier(req.identifier.strip())
    if not enterprise:
        raise HTTPException(status_code=status.HTTP_404_NOT_FOUND,
                            detail="未找到对应企业，请检查企业标识")
    seid = enterprise["seid"]
    eid = enterprise["eid"]

    # Enterprise admin / agent login
    account = database_service.get_account_by_login(seid, eid, req.username)
    if not account:
        raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="账号不存在或已禁用")

    if not verify_password(req.password, account.get("password", "")):
        raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="密码错误")

    # Determine role based on account attribute
    role = "agent"
    if account.get("attribute") == 1:
        role = "enterprise_admin"
    elif account.get("attribute") == 2:
        role = "inspector"

    user_info = {"seid": seid, "eid": eid, "uid": account["id"],
                 "name": account.get("name", ""), "role": role}
    token = create_access_token(user_info)
    return APIResponse(code=0, message="success", data={
        "access_token": token, "token_type": "bearer", "user": user_info,
    })


@router.get("/me", response_model=APIResponse)
async def get_me(user: dict = Depends(get_current_user)):
    """Get current user info from token."""
    return APIResponse(code=0, message="success", data={
        "seid": user.get("seid"),
        "eid": user.get("eid"),
        "uid": user.get("uid"),
        "name": user.get("name"),
        "role": user.get("role"),
    })
