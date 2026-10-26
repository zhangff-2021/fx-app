from fastapi import APIRouter, HTTPException

from models.schemas import GatewayRequest, GatewayControlRequest, APIResponse
from services.rabbitmq import rabbitmq_service

router = APIRouter(prefix="/api/gateways", tags=["Gateways"])

# In-memory gateway store (falls back to DB when available)
_gateway_store: dict[str, dict] = {}


@router.get("", response_model=APIResponse)
async def list_gateways():
    """List all configured gateways."""
    gateways = list(_gateway_store.values())
    return APIResponse(code=0, message="success", data={"gateways": gateways})


@router.get("/{name}", response_model=APIResponse)
async def get_gateway(name: str):
    """Get gateway details by name."""
    gw = _gateway_store.get(name)
    if not gw:
        raise HTTPException(status_code=404, detail=f"Gateway not found: {name}")
    return APIResponse(code=0, message="success", data=gw)


@router.post("", response_model=APIResponse)
async def add_gateway(req: GatewayRequest):
    """Add a new gateway."""
    if req.gateway_name in _gateway_store:
        raise HTTPException(status_code=409, detail=f"Gateway already exists: {req.gateway_name}")

    gw = req.model_dump()
    gw["status"] = "active" if req.register_flag else "inactive"
    _gateway_store[req.gateway_name] = gw

    try:
        rabbitmq_service.send_gateway_control(
            GatewayControlRequest(gateway_name=req.gateway_name, action="add")
        )
    except Exception:
        pass

    return APIResponse(code=0, message=f"Gateway '{req.gateway_name}' added", data=gw)


@router.put("/{name}", response_model=APIResponse)
async def update_gateway(name: str, req: GatewayRequest):
    """Update an existing gateway."""
    if name not in _gateway_store:
        raise HTTPException(status_code=404, detail=f"Gateway not found: {name}")

    gw = req.model_dump()
    gw["status"] = _gateway_store[name].get("status", "active")
    _gateway_store[name] = gw
    return APIResponse(code=0, message=f"Gateway '{name}' updated", data=gw)


@router.delete("/{name}", response_model=APIResponse)
async def delete_gateway(name: str):
    """Delete a gateway."""
    if name not in _gateway_store:
        raise HTTPException(status_code=404, detail=f"Gateway not found: {name}")

    del _gateway_store[name]

    try:
        rabbitmq_service.send_gateway_control(
            GatewayControlRequest(gateway_name=name, action="delete")
        )
    except Exception:
        pass

    return APIResponse(code=0, message=f"Gateway '{name}' deleted")


@router.post("/{name}/control", response_model=APIResponse)
async def control_gateway(name: str, req: GatewayControlRequest):
    """Send a control command to a gateway (start/stop/restart)."""
    if name not in _gateway_store:
        raise HTTPException(status_code=404, detail=f"Gateway not found: {name}")

    valid_actions = {"start", "stop", "restart"}
    if req.action not in valid_actions:
        raise HTTPException(status_code=400, detail=f"Invalid action. Must be one of: {valid_actions}")

    try:
        result = rabbitmq_service.send_gateway_control(req)
        _gateway_store[name]["status"] = "active" if req.action == "start" else "inactive"
        return APIResponse(code=0, message=f"Gateway '{name}' {req.action} command sent", data=result)
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))
