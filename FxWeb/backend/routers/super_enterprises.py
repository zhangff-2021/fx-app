import logging
from fastapi import APIRouter, Depends, HTTPException

from models.schemas import (
    SuperEnterpriseCreate, SuperEnterpriseUpdate, SuperEnterpriseConfigSet, APIResponse,
)
from services.auth import get_current_user, require_role
from services.database import database_service

logger = logging.getLogger(__name__)

router = APIRouter(prefix="/api/super-enterprises", tags=["Super Enterprises"])


@router.get("", response_model=APIResponse)
async def list_super_enterprises(user: dict = Depends(get_current_user)):
    """List all super enterprises."""
    records = database_service.get_super_enterprises()
    return APIResponse(code=0, message="success", data={"records": records})


@router.get("/{seid}", response_model=APIResponse)
async def get_super_enterprise(seid: int, user: dict = Depends(get_current_user)):
    """Get super enterprise by ID."""
    record = database_service.get_super_enterprise_by_id(seid)
    if not record:
        raise HTTPException(status_code=404, detail="Super enterprise not found")
    return APIResponse(code=0, message="success", data=record)


@router.post("", response_model=APIResponse)
async def create_super_enterprise(
    req: SuperEnterpriseCreate,
    user: dict = Depends(require_role("super_admin")),
):
    """Create a new super enterprise (super_admin only)."""
    database_service.create_super_enterprise(req.name)
    return APIResponse(code=0, message="success")


@router.put("/{seid}", response_model=APIResponse)
async def update_super_enterprise(
    seid: int,
    req: SuperEnterpriseUpdate,
    user: dict = Depends(require_role("super_admin")),
):
    """Update super enterprise (super_admin only)."""
    affected = database_service.update_super_enterprise(seid, name=req.name, status=req.status)
    if affected == 0:
        raise HTTPException(status_code=404, detail="Super enterprise not found")
    return APIResponse(code=0, message="success")


@router.get("/{seid}/configs", response_model=APIResponse)
async def get_configs(seid: int, user: dict = Depends(get_current_user)):
    """Get super enterprise configurations."""
    configs = database_service.get_super_enterprise_configs(seid)
    return APIResponse(code=0, message="success", data={"configs": configs})


@router.put("/{seid}/configs", response_model=APIResponse)
async def set_config(
    seid: int,
    req: SuperEnterpriseConfigSet,
    user: dict = Depends(require_role("super_admin")),
):
    """Set super enterprise configuration."""
    database_service.set_super_enterprise_config(seid, req.key, req.value, req.description)
    return APIResponse(code=0, message="success")
