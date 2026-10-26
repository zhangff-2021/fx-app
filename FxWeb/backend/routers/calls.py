from fastapi import APIRouter, HTTPException

from models.schemas import (
    CallInRequest, CallOutRequest, CallControlRequest,
    MediaControlRequest, PlayControlRequest, RecordControlRequest,
    DtmfControlRequest, APIResponse,
)
from services.rabbitmq import rabbitmq_service

router = APIRouter(prefix="/api/calls", tags=["Calls"])


@router.post("/callin", response_model=APIResponse)
async def call_callin(req: CallInRequest):
    """Send a Call-Callin message to FreeSWITCH via RabbitMQ."""
    try:
        result = rabbitmq_service.send_call_callin(req)
        return APIResponse(code=0, message="Call-Callin sent", data=result)
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))


@router.post("/callout", response_model=APIResponse)
async def call_callout(req: CallOutRequest):
    """Send a Call-Callout message to FreeSWITCH via RabbitMQ."""
    try:
        result = rabbitmq_service.send_call_callout(req)
        return APIResponse(code=0, message="Call-Callout sent", data=result)
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))


@router.post("/control", response_model=APIResponse)
async def call_control(req: CallControlRequest):
    """Send a Call-Control message to FreeSWITCH via RabbitMQ."""
    try:
        result = rabbitmq_service.send_call_control(req)
        return APIResponse(code=0, message="Call-Control sent", data=result)
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))


@router.post("/media", response_model=APIResponse)
async def media_control(req: MediaControlRequest):
    """Send a Media-Control message (play/mix/record) via RabbitMQ."""
    try:
        result = rabbitmq_service.send_media_control(req)
        return APIResponse(code=0, message="Media-Control sent", data=result)
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))


@router.post("/play", response_model=APIResponse)
async def play_control(req: PlayControlRequest):
    """Send a Play-Control message via RabbitMQ."""
    try:
        result = rabbitmq_service.send_play_control(req)
        return APIResponse(code=0, message="Play-Control sent", data=result)
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))


@router.post("/record", response_model=APIResponse)
async def record_control(req: RecordControlRequest):
    """Send a Record-Control message via RabbitMQ."""
    try:
        result = rabbitmq_service.send_record_control(req)
        return APIResponse(code=0, message="Record-Control sent", data=result)
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))


@router.post("/dtmf", response_model=APIResponse)
async def dtmf_control(req: DtmfControlRequest):
    """Send a DTMF-Control message via RabbitMQ."""
    try:
        result = rabbitmq_service.send_dtmf_control(req)
        return APIResponse(code=0, message="DTMF-Control sent", data=result)
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))
