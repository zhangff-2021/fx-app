import logging
from fastapi import APIRouter, Depends, HTTPException

from models.schemas import EnterpriseCreate, EnterpriseUpdate, EnterpriseConfigSet, EnterpriseAdminSet, APIResponse
from services.auth import get_current_user, require_role
from services.database import database_service

logger = logging.getLogger(__name__)

router = APIRouter(prefix="/api/enterprises", tags=["Enterprises"])


@router.get("", response_model=APIResponse)
async def list_enterprises(seid: int = None, user: dict = Depends(get_current_user)):
    """List enterprises, optionally filtered by super enterprise ID."""
    effective_seid = seid or user.get("seid")
    records = database_service.get_enterprises(effective_seid)
    return APIResponse(code=0, message="success", data={"records": records})


@router.get("/{eid}", response_model=APIResponse)
async def get_enterprise(eid: int, user: dict = Depends(get_current_user)):
    """Get enterprise by ID."""
    seid = user.get("seid", 0)
    record = database_service.get_enterprise_by_id(seid, eid)
    if not record:
        raise HTTPException(status_code=404, detail="Enterprise not found")
    return APIResponse(code=0, message="success", data=record)


@router.post("", response_model=APIResponse)
async def create_enterprise(
    req: EnterpriseCreate,
    user: dict = Depends(require_role("super_admin")),
):
    """Create a new enterprise under a super enterprise."""
    database_service.create_enterprise(req.seid, req.name, req.app_id, req.app_token, req.app_name)
    return APIResponse(code=0, message="success")


@router.put("/{eid}", response_model=APIResponse)
async def update_enterprise(
    eid: int,
    req: EnterpriseUpdate,
    user: dict = Depends(get_current_user),
):
    """Update enterprise configuration."""
    seid = user.get("seid", 0)
    affected = database_service.update_enterprise(seid, eid, **req.model_dump(exclude_none=True))
    if affected == 0:
        raise HTTPException(status_code=404, detail="Enterprise not found")
    return APIResponse(code=0, message="success")


@router.delete("/{eid}", response_model=APIResponse)
async def delete_enterprise(
    eid: int,
    user: dict = Depends(require_role("super_admin")),
):
    """Delete enterprise (super_admin only)."""
    seid = user.get("seid", 0)
    database_service.delete_enterprise(seid, eid)
    return APIResponse(code=0, message="success")


@router.get("/{eid}/configs", response_model=APIResponse)
async def get_configs(eid: int, user: dict = Depends(get_current_user)):
    """Get enterprise configurations."""
    seid = user.get("seid", 0)
    configs = database_service.get_enterprise_configs(seid, eid)
    return APIResponse(code=0, message="success", data={"configs": configs})


@router.put("/{eid}/configs", response_model=APIResponse)
async def set_config(
    eid: int,
    req: EnterpriseConfigSet,
    user: dict = Depends(get_current_user),
):
    """Set enterprise configuration."""
    seid = user.get("seid", 0)
    database_service.set_enterprise_config(seid, eid, req.key, req.value, req.description)
    return APIResponse(code=0, message="success")


@router.get("/{eid}/admin", response_model=APIResponse)
async def get_admin(eid: int, seid: int = None, user: dict = Depends(require_role("super_admin"))):
    """Get enterprise admin account info."""
    effective_seid = seid or user.get("seid", 0)
    if not effective_seid:
        # System admin: look up seid from enterprise
        ent = database_service.find_enterprise_by_eid(eid)
        if ent:
            effective_seid = ent["seid"]
    admin = database_service.get_enterprise_admin(effective_seid, eid)
    return APIResponse(code=0, message="success", data={"admin": admin})


@router.put("/{eid}/admin", response_model=APIResponse)
async def set_admin(
    eid: int,
    req: EnterpriseAdminSet,
    seid: int = None,
    user: dict = Depends(require_role("super_admin")),
):
    """Set or update enterprise admin account."""
    effective_seid = seid or user.get("seid", 0)
    if not effective_seid:
        ent = database_service.find_enterprise_by_eid(eid)
        if not ent:
            raise HTTPException(status_code=404, detail="Enterprise not found")
        effective_seid = ent["seid"]
    database_service.set_enterprise_admin(effective_seid, eid, req.number, req.password, req.name)
    return APIResponse(code=0, message="success")
