import logging
from typing import Optional

import redis

import config

logger = logging.getLogger(__name__)


class RedisService:
    def __init__(self):
        self.host = config.REDIS_HOST
        self.port = config.REDIS_PORT
        self.password = config.REDIS_PASS
        self._client: Optional[redis.Redis] = None

    def get_client(self) -> redis.Redis:
        if self._client is None:
            self._client = redis.Redis(
                host=self.host,
                port=self.port,
                password=self.password or None,
                decode_responses=True,
                socket_timeout=5,
            )
        return self._client

    def get(self, key: str) -> Optional[str]:
        try:
            return self.get_client().get(key)
        except Exception as e:
            logger.error(f"Redis GET error: {e}")
            return None

    def set(self, key: str, value: str, ex: Optional[int] = None) -> bool:
        try:
            self.get_client().set(key, value, ex=ex)
            return True
        except Exception as e:
            logger.error(f"Redis SET error: {e}")
            return False

    def delete(self, key: str) -> bool:
        try:
            self.get_client().delete(key)
            return True
        except Exception as e:
            logger.error(f"Redis DELETE error: {e}")
            return False

    def keys(self, pattern: str = "*") -> list[str]:
        try:
            return self.get_client().keys(pattern)
        except Exception as e:
            logger.error(f"Redis KEYS error: {e}")
            return []

    def hgetall(self, name: str) -> dict:
        try:
            return self.get_client().hgetall(name)
        except Exception as e:
            logger.error(f"Redis HGETALL error: {e}")
            return {}

    def hset(self, name: str, key: str, value: str) -> bool:
        try:
            self.get_client().hset(name, key, value)
            return True
        except Exception as e:
            logger.error(f"Redis HSET error: {e}")
            return False

    def health_check(self) -> dict:
        try:
            client = self.get_client()
            client.ping()
            info = client.info("server")
            return {
                "status": "connected",
                "host": self.host,
                "port": self.port,
                "redis_version": info.get("redis_version", "unknown"),
            }
        except Exception as e:
            return {
                "status": "disconnected",
                "host": self.host,
                "port": self.port,
                "error": str(e),
            }


redis_service = RedisService()
