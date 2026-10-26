import logging
from fastapi import APIRouter, Depends, HTTPException, Query
from mysql.connector import Error as MySQLError

from models.schemas import AccountCreate, AccountUpdate, APIResponse
from services.auth import get_current_user, require_role
from services.database import database_service

logger = logging.getLogger(__name__)

router = APIRouter(prefix="/api/accounts", tags=["Accounts"])


def _resolve_seid(user: dict, eid: int = None) -> int:
    """Resolve effective seid: for system admin, look up from enterprise."""
    seid = user.get("seid", 0)
    if seid:
        return seid
    if eid:
        ent = database_service.find_enterprise_by_eid(eid)
        if ent:
            return ent["seid"]
    return 0


@router.get("", response_model=APIResponse)
async def list_accounts(
    eid: int = None,
    page: int = Query(1, ge=1),
    page_size: int = Query(20, ge=1, le=100),
    user: dict = Depends(get_current_user),
):
    """List accounts (seats) under current enterprise."""
    effective_eid = eid or user.get("eid")
    seid = user.get("seid", 0)
    # System admin without eid filter: show all accounts
    if seid == 0 and not effective_eid:
        effective_seid = None
    else:
        effective_seid = _resolve_seid(user, effective_eid)
    result = database_service.get_accounts(effective_seid, effective_eid, page, page_size)
    return APIResponse(code=0, message="success", data=result)


@router.get("/states", response_model=APIResponse)
async def get_account_states(eid: int = None, user: dict = Depends(get_current_user)):
    """Get real-time state of all accounts."""
    effective_eid = eid or user.get("eid")
    seid = user.get("seid", 0)
    if seid == 0 and not effective_eid:
        effective_seid = None
    else:
        effective_seid = _resolve_seid(user, effective_eid)
    records = database_service.get_account_realtime_state(effective_seid, effective_eid)
    return APIResponse(code=0, message="success", data={"records": records})


@router.get("/state-configs", response_model=APIResponse)
async def get_state_configs(eid: int = None, user: dict = Depends(get_current_user)):
    """Get custom state definitions for the enterprise."""
    effective_eid = eid or user.get("eid")
    seid = user.get("seid", 0)
    if seid == 0 and not effective_eid:
        effective_seid = None
    else:
        effective_seid = _resolve_seid(user, effective_eid)
    configs = database_service.get_account_state_configs(effective_seid, effective_eid)
    return APIResponse(code=0, message="success", data={"configs": configs})


@router.get("/{uid}", response_model=APIResponse)
async def get_account(uid: int, user: dict = Depends(get_current_user)):
    """Get account details by ID."""
    seid = user.get("seid", 0)
    record = database_service.get_account_by_id(seid, uid)
    # Fallback for system admin: look up without seid filter
    if not record and seid == 0:
        record = database_service.get_account_by_id_any_seid(uid)
    if not record:
        raise HTTPException(status_code=404, detail="Account not found")
    return APIResponse(code=0, message="success", data=record)


@router.post("", response_model=APIResponse)
async def create_account(
    eid: int,
    req: AccountCreate,
    user: dict = Depends(require_role("super_admin", "enterprise_admin")),
):
    """Create a new account (seat)."""
    effective_seid = _resolve_seid(user, eid)
    existing = database_service.get_account_by_number(effective_seid, eid, req.number)
    if existing:
        raise HTTPException(status_code=400, detail=f"Account number '{req.number}' already exists")
    # Store password as plain text for SIP/FreeSWITCH compatibility
    try:
        database_service.create_account(
            effective_seid, eid, req.name, req.number, req.password,
            work_number=req.work_number, attribute=req.attribute, mode=req.mode,
        )
    except MySQLError as e:
        logger.error(f"Failed to create account: {e}")
        if "Duplicate" in str(e):
            raise HTTPException(status_code=400, detail=f"账号 '{req.number}' 已存在或数据冲突")
        raise HTTPException(status_code=500, detail="创建账号失败")
    # Sync to FreeSWITCH mccp_account
    database_service.sync_mccp_account_create(effective_seid, eid, req.number, req.password)
    return APIResponse(code=0, message="success")


@router.put("/{uid}", response_model=APIResponse)
async def update_account(
    uid: int,
    req: AccountUpdate,
    user: dict = Depends(require_role("super_admin", "enterprise_admin")),
):
    """Update account details."""
    seid = user.get("seid", 0)
    data = req.model_dump(exclude_none=True)
    # Keep password as plain text (no hashing) for SIP/FreeSWITCH
    try:
        affected = database_service.update_account(seid, uid, **data)
        if affected == 0:
            record = database_service.get_account_by_id_any_seid(uid)
            if record:
                seid = record["seid"]
                affected = database_service.update_account(seid, uid, **data)
        if affected == 0:
            raise HTTPException(status_code=404, detail="Account not found")
    except MySQLError as e:
        logger.error(f"Failed to update account {uid}: {e}")
        if "Duplicate" in str(e):
            raise HTTPException(status_code=400, detail="账号数据冲突")
        raise HTTPException(status_code=500, detail="更新账号失败")
    # Sync to FreeSWITCH mccp_account
    updated = database_service.get_account_by_id_any_seid(uid)
    if updated:
        database_service.sync_mccp_account_update(seid, updated["eid"], updated["number"], updated["password"])
    return APIResponse(code=0, message="success")


@router.delete("/{uid}", response_model=APIResponse)
async def delete_account(
    uid: int,
    user: dict = Depends(require_role("super_admin", "enterprise_admin")),
):
    """Delete an account."""
    seid = user.get("seid", 0)
    # Look up account first for sync
    record = database_service.get_account_by_id_any_seid(uid)
    affected = database_service.delete_account(seid, uid)
    if affected == 0 and record:
        database_service.delete_account(record["seid"], uid)
        seid = record["seid"]
    # Sync deletion to FreeSWITCH mccp_account
    if record:
        database_service.sync_mccp_account_delete(seid, record["eid"], record["number"])
    return APIResponse(code=0, message="success")
