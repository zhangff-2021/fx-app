import logging
from fastapi import APIRouter, Depends, HTTPException, Query

from models.schemas import ExternalNumberCreate, ExternalNumberUpdate, APIResponse
from services.auth import get_current_user
from services.database import database_service

logger = logging.getLogger(__name__)

router = APIRouter(prefix="/api/external-numbers", tags=["External Numbers"])


@router.get("", response_model=APIResponse)
async def list_external_numbers(
    eid: int = Query(None),
    page: int = Query(1, ge=1),
    page_size: int = Query(20, ge=1, le=200),
    user: dict = Depends(get_current_user),
):
    """List external numbers with pagination."""
    role = user.get("role", "")
    seid = user.get("seid", 0)
    if role == "super_admin":
        effective_seid = seid if seid else None
        effective_eid = eid
    else:
        effective_seid = seid
        effective_eid = user.get("eid")
    result = database_service.get_external_numbers(effective_seid, effective_eid, page, page_size)
    return APIResponse(code=0, message="success", data=result)


@router.get("/{number_id}", response_model=APIResponse)
async def get_external_number(number_id: int, user: dict = Depends(get_current_user)):
    """Get external number by ID."""
    seid = user.get("seid", 0)
    record = database_service.get_external_number_by_id(seid, number_id)
    if not record:
        raise HTTPException(status_code=404, detail="External number not found")
    return APIResponse(code=0, message="success", data=record)


@router.post("", response_model=APIResponse)
async def create_external_number(
    req: ExternalNumberCreate,
    user: dict = Depends(get_current_user),
):
    """Create a new external number."""
    seid = user.get("seid", 0)
    eid = req.eid or user.get("eid", 0)
    data = req.model_dump(exclude_none=True, exclude={"eid"})
    database_service.create_external_number(seid, eid, req.pub_name, req.pub_number, **data)
    return APIResponse(code=0, message="success")


@router.put("/{number_id}", response_model=APIResponse)
async def update_external_number(
    number_id: int,
    req: ExternalNumberUpdate,
    user: dict = Depends(get_current_user),
):
    """Update external number."""
    seid = user.get("seid", 0)
    affected = database_service.update_external_number(
        seid, number_id, **req.model_dump(exclude_none=True)
    )
    if affected == 0:
        raise HTTPException(status_code=404, detail="External number not found")
    return APIResponse(code=0, message="success")


@router.delete("/{number_id}", response_model=APIResponse)
async def delete_external_number(
    number_id: int,
    user: dict = Depends(get_current_user),
):
    """Delete external number."""
    seid = user.get("seid", 0)
    database_service.delete_external_number(seid, number_id)
    return APIResponse(code=0, message="success")
