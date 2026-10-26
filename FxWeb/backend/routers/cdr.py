from fastapi import APIRouter, HTTPException, Query

from models.schemas import APIResponse
from services.database import database_service

router = APIRouter(prefix="/api/cdr", tags=["CDR"])


@router.get("", response_model=APIResponse)
async def get_cdr_list(
    page: int = Query(1, ge=1),
    page_size: int = Query(20, ge=1, le=100),
    caller: str = Query(None),
    callee: str = Query(None),
):
    """Get CDR (Call Detail Records) list with pagination."""
    try:
        result = database_service.get_cdr_list(page, page_size, caller, callee)
        return APIResponse(code=0, message="success", data=result)
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))


@router.get("/{cdr_id}", response_model=APIResponse)
async def get_cdr_detail(cdr_id: int):
    """Get a specific CDR record by ID."""
    try:
        record = database_service.get_cdr_by_id(cdr_id)
        if not record:
            raise HTTPException(status_code=404, detail="CDR record not found")
        return APIResponse(code=0, message="success", data=record)
    except HTTPException:
        raise
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))
