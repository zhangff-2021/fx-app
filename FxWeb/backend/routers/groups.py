import logging
from fastapi import APIRouter, Depends, HTTPException

from models.schemas import GroupCreate, GroupUpdate, GroupMemberAdd, APIResponse
from services.auth import get_current_user, require_role
from services.database import database_service

logger = logging.getLogger(__name__)

router = APIRouter(prefix="/api/groups", tags=["Groups"])


@router.get("", response_model=APIResponse)
async def list_groups(eid: int = None, user: dict = Depends(get_current_user)):
    """List all groups (skill queues)."""
    seid = user.get("seid", 0)
    effective_eid = eid or user.get("eid")
    records = database_service.get_groups(seid, effective_eid)
    return APIResponse(code=0, message="success", data={"records": records})


@router.get("/{gid}", response_model=APIResponse)
async def get_group(gid: int, user: dict = Depends(get_current_user)):
    """Get group details."""
    seid = user.get("seid", 0)
    record = database_service.get_group_by_id(seid, gid)
    if not record:
        raise HTTPException(status_code=404, detail="Group not found")
    return APIResponse(code=0, message="success", data=record)


@router.post("", response_model=APIResponse)
async def create_group(
    eid: int,
    req: GroupCreate,
    user: dict = Depends(require_role("super_admin", "enterprise_admin")),
):
    """Create a new group."""
    seid = user.get("seid", 0)
    database_service.create_group(
        seid, eid, req.name, req.parent_id, req.group_type, req.seat_policy,
    )
    return APIResponse(code=0, message="success")


@router.put("/{gid}", response_model=APIResponse)
async def update_group(
    gid: int,
    req: GroupUpdate,
    user: dict = Depends(require_role("super_admin", "enterprise_admin")),
):
    """Update group configuration."""
    seid = user.get("seid", 0)
    affected = database_service.update_group(seid, gid, **req.model_dump(exclude_none=True))
    if affected == 0:
        raise HTTPException(status_code=404, detail="Group not found")
    return APIResponse(code=0, message="success")


@router.delete("/{gid}", response_model=APIResponse)
async def delete_group(
    gid: int,
    user: dict = Depends(require_role("super_admin", "enterprise_admin")),
):
    """Delete group and its member associations."""
    seid = user.get("seid", 0)
    database_service.delete_group(seid, gid)
    return APIResponse(code=0, message="success")


@router.get("/{gid}/members", response_model=APIResponse)
async def get_group_members(gid: int, user: dict = Depends(get_current_user)):
    """List members of a group."""
    seid = user.get("seid", 0)
    members = database_service.get_group_members(seid, gid)
    return APIResponse(code=0, message="success", data={"members": members})


@router.post("/{gid}/members", response_model=APIResponse)
async def add_group_member(
    gid: int,
    eid: int,
    req: GroupMemberAdd,
    user: dict = Depends(require_role("super_admin", "enterprise_admin")),
):
    """Add a member to a group."""
    seid = user.get("seid", 0)
    database_service.add_group_member(seid, eid, gid, req.uid, req.role)
    return APIResponse(code=0, message="success")


@router.delete("/{gid}/members/{uid}", response_model=APIResponse)
async def remove_group_member(
    gid: int,
    uid: int,
    user: dict = Depends(require_role("super_admin", "enterprise_admin")),
):
    """Remove a member from a group."""
    seid = user.get("seid", 0)
    database_service.remove_group_member(seid, gid, uid)
    return APIResponse(code=0, message="success")
