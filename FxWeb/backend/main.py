import logging

from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware

from routers import calls, ivr, gateways, system, cdr, auth, super_enterprises, enterprises, accounts, groups, external_numbers, freeswitch
import config

logging.basicConfig(
    level=logging.INFO,
    format="%(asctime)s [%(levelname)s] %(name)s: %(message)s",
)
logger = logging.getLogger(__name__)

app = FastAPI(
    title="FXCall Web API",
    description="Web management API for FXCall communication platform",
    version="1.0.0",
    docs_url="/docs",
    redoc_url="/redoc",
)

app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# Register routers
app.include_router(auth.router)
app.include_router(super_enterprises.router)
app.include_router(enterprises.router)
app.include_router(accounts.router)
app.include_router(groups.router)
app.include_router(external_numbers.router)
app.include_router(calls.router)
app.include_router(ivr.router)
app.include_router(gateways.router)
app.include_router(system.router)
app.include_router(cdr.router)
app.include_router(freeswitch.router)


@app.get("/")
async def root():
    return {
        "name": "FXCall Web API",
        "version": "1.0.0",
        "docs": "/docs",
    }


@app.get("/api/health")
async def quick_health():
    return {"status": "ok"}


if __name__ == "__main__":
    import uvicorn
    uvicorn.run("main:app", host=config.API_HOST, port=config.API_PORT, reload=True)
