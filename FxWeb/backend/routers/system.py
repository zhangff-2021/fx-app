import subprocess
import platform
from fastapi import APIRouter

from models.schemas import APIResponse
from services.rabbitmq import rabbitmq_service
from services.redis_service import redis_service
from services.database import database_service

router = APIRouter(prefix="/api/system", tags=["System"])

MODULE_DEFINITIONS = [
    {"name": "ACMS", "container": "acms-0", "description": "Auto Call Management Service"},
    {"name": "CCMS", "container": "ccms-0", "description": "Call Center Management Service"},
    {"name": "CIMS", "container": "cims-0", "description": "Call Information Management Service"},
    {"name": "ECMS", "container": "ecms-0", "description": "Enterprise Management Service"},
    {"name": "GCMS", "container": "gcms-0", "description": "Gateway Control Management Service"},
    {"name": "PCMS", "container": "pcms-0", "description": "Platform Control Management Service"},
    {"name": "PXMS", "container": "pxms-0", "description": "PBX Exchange Management Service"},
    {"name": "VCMS", "container": "vcms-0", "description": "Voice Control Management Service"},
    {"name": "RAMS", "container": "rams-0", "description": "Resource Access Management Service"},
    {"name": "NLPS", "container": "nlps-0", "description": "NLP Voice Service"},
    {"name": "DBMS", "container": "dbms-0", "description": "Database Management Service"},
]


def _check_docker_container(container_name: str) -> str:
    """Check if a Docker container is running."""
    try:
        result = subprocess.run(
            ["docker", "inspect", "-f", "{{.State.Status}}", container_name],
            capture_output=True, text=True, timeout=5,
        )
        if result.returncode == 0:
            return result.stdout.strip()
        return "not_found"
    except Exception:
        return "unknown"


@router.get("/modules", response_model=APIResponse)
async def get_module_status():
    """Get status of all FxApp modules."""
    modules = []
    for mod in MODULE_DEFINITIONS:
        status = _check_docker_container(mod["container"])
        modules.append({
            "name": mod["name"],
            "container_name": mod["container"],
            "status": status,
            "description": mod["description"],
        })
    return APIResponse(code=0, message="success", data={"modules": modules})


@router.get("/health", response_model=APIResponse)
async def health_check():
    """Check connectivity to all backend services."""
    rabbitmq_health = rabbitmq_service.health_check()
    redis_health = redis_service.health_check()
    db_health = database_service.health_check()

    all_ok = (
        rabbitmq_health["status"] == "connected"
        and redis_health["status"] == "connected"
        and db_health["status"] == "connected"
    )

    return APIResponse(
        code=0 if all_ok else 1,
        message="All services healthy" if all_ok else "Some services are down",
        data={
            "rabbitmq": rabbitmq_health,
            "redis": redis_health,
            "database": db_health,
        },
    )


@router.get("/info", response_model=APIResponse)
async def system_info():
    """Get basic system information."""
    return APIResponse(
        code=0,
        message="success",
        data={
            "platform": platform.platform(),
            "python_version": platform.python_version(),
            "hostname": platform.node(),
            "architecture": platform.machine(),
        },
    )
