import os
import secrets
import logging

logger = logging.getLogger(__name__)

# Database
DB_HOST = os.getenv("DB_HOST", "localhost")
DB_PORT = int(os.getenv("DB_PORT", "3306"))
DB_USER = os.getenv("DB_USER", "root")
DB_PASS = os.getenv("DB_PASS", "fxPbx_2019")
DB_NAME = os.getenv("DB_NAME", "fx_dev_db")

# Redis
REDIS_HOST = os.getenv("REDIS_HOST", "127.0.0.1")
REDIS_PORT = int(os.getenv("REDIS_PORT", "9900"))
REDIS_PASS = os.getenv("REDIS_PASS", "fxPbx_2019")

# RabbitMQ
RABBIT_MQ_HOST = os.getenv("RABBIT_MQ_HOST", "127.0.0.1")
RABBIT_MQ_PORT = int(os.getenv("RABBIT_MQ_PORT", "5672"))
RABBIT_MQ_USER = os.getenv("RABBIT_MQ_USER", "test")
RABBIT_MQ_PASS = os.getenv("RABBIT_MQ_PASS", "jackFx_2019")
RABBIT_MQ_EXCHANGE = os.getenv("RABBIT_MQ_EXCHANGE", "G_FSC_0")
RABBIT_MQ_QUEUE = os.getenv("RABBIT_MQ_QUEUE", "G_FSC_0")

# FreeSWITCH ESL
ESL_HOST = os.getenv("ESL_HOST", "127.0.0.1")
ESL_PORT = int(os.getenv("ESL_PORT", "8021"))
ESL_PASSWORD = os.getenv("ESL_PASSWORD", "ClueCon")

# API
API_HOST = os.getenv("API_HOST", "0.0.0.0")
API_PORT = int(os.getenv("API_PORT", "8000"))

# JWT
JWT_SECRET_KEY = os.getenv("JWT_SECRET_KEY")
if not JWT_SECRET_KEY:
    # 未配置时生成临时随机密钥：进程重启即失效，仅用于本地开发/演示，禁止生产依赖
    JWT_SECRET_KEY = secrets.token_urlsafe(32)
    logger.warning(
        "JWT_SECRET_KEY 未通过环境变量设置，已生成临时随机密钥（进程重启后失效）。"
        "生产环境务必在 .env 中配置稳定且强随机的 JWT_SECRET_KEY。"
    )
JWT_ALGORITHM = "HS256"
JWT_EXPIRE_MINUTES = int(os.getenv("JWT_EXPIRE_MINUTES", "480"))

# IVR configs directory
IVR_CONFIG_DIR = os.getenv("IVR_CONFIG_DIR", os.path.join(os.path.dirname(__file__), "..", "..", "FxApp", "IVR"))
