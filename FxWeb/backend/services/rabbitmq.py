import json
import time
import random
import string
import logging
from typing import Optional

import pika

import config

logger = logging.getLogger(__name__)


class RabbitMQService:
    def __init__(self):
        self.host = config.RABBIT_MQ_HOST
        self.port = config.RABBIT_MQ_PORT
        self.user = config.RABBIT_MQ_USER
        self.password = config.RABBIT_MQ_PASS
        self.exchange = config.RABBIT_MQ_EXCHANGE
        self.queue = config.RABBIT_MQ_QUEUE

    def _get_credentials(self):
        return pika.PlainCredentials(self.user, self.password)

    def _get_parameters(self):
        return pika.ConnectionParameters(
            self.host, self.port, "/", self._get_credentials()
        )

    def _generate_msg_id(self) -> str:
        timestamp = str(int(time.time()))
        random_str = "".join(random.sample(string.ascii_letters + string.digits, 8))
        return f"{random_str}_{timestamp}"

    def send_message(
        self,
        msg_name: str,
        msg_addr: str,
        call_conf: str,
        channel_name: str,
        channel_uuid: str,
        extra_data: Optional[dict] = None,
        exchange: Optional[str] = None,
        queue: Optional[str] = None,
    ) -> dict:
        """Send a message to RabbitMQ following the FxApp protocol."""
        msg_id = self._generate_msg_id()

        data = {
            "Msg-Name": msg_name,
            "Msg-Addr": msg_addr,
            "Call-Conf": call_conf,
            "Channel-Name": channel_name,
            "Channel-Uuid": channel_uuid,
        }
        if extra_data:
            data.update(extra_data)

        body = json.dumps(data)
        target_exchange = exchange or self.exchange
        target_queue = queue or self.queue

        try:
            connection = pika.BlockingConnection(self._get_parameters())
            channel = connection.channel()

            properties = pika.BasicProperties(
                message_id=msg_id,
                reply_to=msg_addr,
                type="1",
            )
            channel.basic_publish(
                exchange=target_exchange,
                routing_key=target_queue,
                properties=properties,
                body=body,
            )
            connection.close()

            logger.info(f"Message sent: {msg_name} to {target_exchange}/{target_queue}")
            return {"status": "sent", "msg_id": msg_id, "data": data}
        except Exception as e:
            logger.error(f"Failed to send message: {e}")
            raise

    def send_call_callin(self, req, exchange=None, queue=None) -> dict:
        return self.send_message(
            msg_name="Call-Callin",
            msg_addr=req.src_mq_id,
            call_conf=req.msg_key,
            channel_name=req.channel_name,
            channel_uuid=req.channel_uuid,
            extra_data={
                "Invite-Contact": req.invite_contact,
                "Invite-From-Uri": req.invite_from_uri,
                "Invite-From-Display": req.invite_from_display,
                "Invite-Route-Uri": req.invite_route_uri,
            },
            exchange=exchange,
            queue=queue,
        )

    def send_call_callout(self, req, exchange=None, queue=None) -> dict:
        return self.send_message(
            msg_name="Call-Callout",
            msg_addr=req.src_mq_id,
            call_conf=req.msg_key,
            channel_name=req.channel_name,
            channel_uuid=req.channel_uuid,
            extra_data={
                "Invite-Contact": req.invite_contact,
                "Invite-From-Uri": req.invite_from_uri,
                "Invite-From-Display": req.invite_from_display,
                "Invite-Route-Uri": req.invite_route_uri,
            },
            exchange=exchange,
            queue=queue,
        )

    def send_call_control(self, req, exchange=None, queue=None) -> dict:
        return self.send_message(
            msg_name="Call-Control",
            msg_addr=req.src_mq_id,
            call_conf=req.msg_key,
            channel_name=req.channel_name,
            channel_uuid=req.channel_uuid,
            extra_data={"Control-Act": req.control_act},
            exchange=exchange,
            queue=queue,
        )

    def send_media_control(self, req, exchange=None, queue=None) -> dict:
        extra = {"Control-Act": req.control_act}
        if req.peer_uuid:
            extra["Peer-Uuid"] = req.peer_uuid
        return self.send_message(
            msg_name="Media-Control",
            msg_addr=req.src_mq_id,
            call_conf=req.msg_key,
            channel_name=req.channel_name,
            channel_uuid=req.channel_uuid,
            extra_data=extra,
            exchange=exchange,
            queue=queue,
        )

    def send_dtmf_control(self, req, exchange=None, queue=None) -> dict:
        return self.send_message(
            msg_name="Dtmf-Control",
            msg_addr=req.src_mq_id,
            call_conf=req.msg_key,
            channel_name=req.channel_name,
            channel_uuid=req.channel_uuid,
            extra_data={"Control-Act": req.control_act},
            exchange=exchange,
            queue=queue,
        )

    def send_play_control(self, req, exchange=None, queue=None) -> dict:
        return self.send_message(
            msg_name="Play-Control",
            msg_addr=req.src_mq_id,
            call_conf=req.msg_key,
            channel_name=req.channel_name,
            channel_uuid=req.channel_uuid,
            extra_data={"File-Path": req.file_path},
            exchange=exchange,
            queue=queue,
        )

    def send_record_control(self, req, exchange=None, queue=None) -> dict:
        return self.send_message(
            msg_name="Record-Control",
            msg_addr=req.src_mq_id,
            call_conf=req.msg_key,
            channel_name=req.channel_name,
            channel_uuid=req.channel_uuid,
            extra_data={
                "Record-Path": req.record_path,
                "Action": req.action,
            },
            exchange=exchange,
            queue=queue,
        )

    def send_gateway_control(self, req, exchange=None, queue=None) -> dict:
        return self.send_message(
            msg_name="Gateway-Control",
            msg_addr="web_admin",
            call_conf="",
            channel_name="",
            channel_uuid="",
            extra_data={
                "Gateway-Name": req.gateway_name,
                "Action": req.action,
            },
            exchange=exchange,
            queue=queue,
        )

    def health_check(self) -> dict:
        """Check if RabbitMQ is reachable."""
        try:
            connection = pika.BlockingConnection(self._get_parameters())
            connection.close()
            return {"status": "connected", "host": self.host, "port": self.port}
        except Exception as e:
            return {"status": "disconnected", "host": self.host, "port": self.port, "error": str(e)}


rabbitmq_service = RabbitMQService()
