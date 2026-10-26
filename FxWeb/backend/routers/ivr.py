import json
import os
import re
from fastapi import APIRouter, HTTPException

from models.schemas import IVRConfig, IVRUpdateRequest, APIResponse
import config

router = APIRouter(prefix="/api/ivr", tags=["IVR"])


def _list_ivr_files() -> list[dict]:
    """List all IVR config files."""
    ivr_dir = config.IVR_CONFIG_DIR
    files = []
    if os.path.isdir(ivr_dir):
        for f in sorted(os.listdir(ivr_dir)):
            if f.endswith(".txt") or f.endswith(".xml"):
                filepath = os.path.join(ivr_dir, f)
                size = os.path.getsize(filepath)
                files.append({"name": f, "size": size, "type": f.split(".")[-1]})
    return files


def _parse_ivr_txt(filepath: str) -> dict:
    """Parse a TXT-format IVR config file."""
    with open(filepath, "r", encoding="utf-8") as f:
        content = f.read()
    try:
        data = json.loads(content)
        return data
    except json.JSONDecodeError:
        return {"name": os.path.basename(filepath), "raw": content}


@router.get("/list", response_model=APIResponse)
async def list_ivr_configs():
    """List all available IVR configuration files."""
    files = _list_ivr_files()
    return APIResponse(code=0, message="success", data={"files": files})


@router.get("/config/{filename}", response_model=APIResponse)
async def get_ivr_config(filename: str):
    """Get a specific IVR configuration file content."""
    ivr_dir = config.IVR_CONFIG_DIR
    filepath = os.path.join(ivr_dir, filename)

    if not os.path.isfile(filepath):
        raise HTTPException(status_code=404, detail=f"IVR config not found: {filename}")

    # Prevent path traversal
    if ".." in filename or "/" in filename or "\\" in filename:
        raise HTTPException(status_code=400, detail="Invalid filename")

    with open(filepath, "r", encoding="utf-8") as f:
        content = f.read()

    if filename.endswith(".txt"):
        try:
            data = json.loads(content)
            return APIResponse(code=0, message="success", data={"filename": filename, "config": data})
        except json.JSONDecodeError:
            return APIResponse(code=0, message="success", data={"filename": filename, "raw": content})
    else:
        return APIResponse(code=0, message="success", data={"filename": filename, "raw": content})


@router.post("/config/{filename}", response_model=APIResponse)
async def update_ivr_config(filename: str, req: IVRUpdateRequest):
    """Update an IVR configuration file."""
    ivr_dir = config.IVR_CONFIG_DIR
    filepath = os.path.join(ivr_dir, filename)

    if ".." in filename or "/" in filename or "\\" in filename:
        raise HTTPException(status_code=400, detail="Invalid filename")

    if not os.path.isfile(filepath):
        raise HTTPException(status_code=404, detail=f"IVR config not found: {filename}")

    if not filename.endswith(".txt"):
        raise HTTPException(status_code=400, detail="Only TXT format configs can be updated via API")

    with open(filepath, "r", encoding="utf-8") as f:
        existing = json.loads(f.read())

    if req.name is not None:
        existing["name"] = req.name
    if req.nodetree is not None:
        existing["nodetree"] = [node.model_dump(exclude_none=True) for node in req.nodetree]

    with open(filepath, "w", encoding="utf-8") as f:
        f.write(json.dumps(existing, ensure_ascii=False, indent=2))

    return APIResponse(code=0, message=f"IVR config '{filename}' updated", data=existing)


@router.post("/config", response_model=APIResponse)
async def create_ivr_config(req: IVRConfig):
    """Create a new IVR configuration file."""
    ivr_dir = config.IVR_CONFIG_DIR
    safe_name = re.sub(r"[^\w\-]", "_", req.name)
    filename = f"{safe_name}_ivr.txt"
    filepath = os.path.join(ivr_dir, filename)

    if os.path.exists(filepath):
        raise HTTPException(status_code=409, detail=f"IVR config already exists: {filename}")

    data = req.model_dump()
    with open(filepath, "w", encoding="utf-8") as f:
        f.write(json.dumps(data, ensure_ascii=False, indent=2))

    return APIResponse(code=0, message=f"IVR config '{filename}' created", data={"filename": filename})


@router.delete("/config/{filename}", response_model=APIResponse)
async def delete_ivr_config(filename: str):
    """Delete an IVR configuration file."""
    ivr_dir = config.IVR_CONFIG_DIR
    filepath = os.path.join(ivr_dir, filename)

    if ".." in filename or "/" in filename or "\\" in filename:
        raise HTTPException(status_code=400, detail="Invalid filename")

    if not os.path.isfile(filepath):
        raise HTTPException(status_code=404, detail=f"IVR config not found: {filename}")

    os.remove(filepath)
    return APIResponse(code=0, message=f"IVR config '{filename}' deleted")
