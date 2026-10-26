#!/usr/bin/env python
import pika
import json
import time
import sys, getopt
import random
import string

def declareMQExchange(remoteIp, exchanges, queueName):
    "  declare rabbitMQ Exchange before using"
    credentials = pika.PlainCredentials('test', 'test123456')
    parameters = pika.ConnectionParameters(remoteIp, 5672, '/', credentials)
    connection = pika.BlockingConnection(parameters)
    channel = connection.channel(channel_number=1)

    channel.exchange_declare(exchange=exchanges, auto_delete=True, durable=False)
    channel.queue_declare(queue=queueName)
    channel.queue_bind(exchange=exchanges, queue=queueName)

def sendDataToMQ(remoteIp, exchanges, queueName, mqUser, mqPasswd, keys, froms, mes_type, body):
    '''
    send data to rabbitMQ server
    :param remoteIp:
    :param exchanges:
    :param queueName:
    :param keys:
    :param froms:
    :param mes_type:
    :param body:
    :return:
    '''
    credentials = pika.PlainCredentials(mqUser, mqPasswd)
    parameters = pika.ConnectionParameters(remoteIp, 5672, '/', credentials)
    connection = pika.BlockingConnection(parameters)
    channel = connection.channel()

    properties = pika.BasicProperties(
        message_id=keys,
        reply_to=froms,
        type=mes_type
    )
    channel.basic_publish(exchange=exchanges,
                          routing_key=queueName,
                          properties=properties,
                          body=body)
    connection.close()

def sendJsonDataToMQ(remoteIp, exchanges, queueName, mqUser, mqPasswd, keys, froms, mes_type, data):
    '''
        send json data to mq server
    '''

    body = json.dumps(data)
    sendDataToMQ(remoteIp, exchanges, queueName, mqUser, mqPasswd, keys, froms, mes_type, body)


def working(channel):
    sendJsonDataToMQ(remoteIp="10.0.1.77", exchanges="ccp_unicom_4", queueName="ccp_rpgbal_4", keys="13902020399_1001_0000000e_conf_1551256392", froms="rp_spec_4:rp_spec_1098_00000011", mes_type="2", data={"src":"rp", "srcMqId": "rp_spec_4:rp_spec_1098_00000011", "msgKey":"13902020399_1001_0000000e_conf_1551256392", "msgType": "2", "eid": "0000000e", "timestamp": 1551256502, "msgId": "iWprcRsx_1551256502", "ccgeid": "1", "groupType": "1", "data": {"msg": {"action": "1"}}},channel=channel)

def sendMsg(remoteIp, exchanges, queueName, mqUser, mqPasswd, srcMqId, msgKey, msgType, channelName, channelUuid, inviteContact, inviteFromUri, inviteFromDisplay, inviteRouteUri):
    timestamp = str(int(time.time()))
    randomStr =  ''.join(random.sample(string.ascii_letters + string.digits, 8))
    msgId = randomStr+"_"+timestamp
    keys = msgKey
    froms = srcMqId
    mes_type = msgType

    data = {
        "MsgName": "Media-Control",
        "MsgAddr": froms,
        "CallConf": msgKey,
        "ChannelName": channelName,
        "ChannelUuid": channelUuid,
        "Data": [
             {
               "action": "AddGateway",
               "name": "g243n1065",
               "username": "g243n1065",
               "realm": "*",
               "from-user": "g243n1065",
               "from-domain": "cc-jskf02-cr-test-sp.emic.com.cn:9500",
               "password": "123456",
               "proxy": "47.100.96.231:9996",
               "expire-seconds": "900",
               "register": "true",
               "register-transport": "tcp",
               "retry-seconds": "90",
               "extension-in-contact": "true",
             }
        ],
        }

    sendJsonDataToMQ(remoteIp, exchanges, queueName, mqUser, mqPasswd, keys, froms, mes_type, data)

#if mes_type == 3:
#data = {"Msg-Name": "Call-Control","Msg-Addr": srcMqId,"Call-Conf": msgKey,"Channel-Name": channelName,"Channel-Uuid": channelUuid,"Control-Act": inviteRouteUri}
#elif mes_type == 4:
#data = {"Msg-Name": "Media-Control","Msg-Addr": srcMqId,"Call-Conf": msgKey,"Channel-Name": channelName,"Channel-Uuid": channelUuid,"Control-Act": inviteRouteUri,"Peer-Uuid": inviteContact}	

if __name__ == "__main__":
    '''
    send message to mq
    '''
    helpMsg = '''
        -h: this help message
        -r: remoteIp
        -u: mqUser
        -p: mqPasswd 
        -e: exchange
        -q: queue
        -s: srcMqId
        -k: msgKey
        -t: msgType
        -c: ccgeid
        -d: eid
        -g: groupType
        -x: action
        -a: taskId'''
    opts, args = getopt.getopt(sys.argv[1:], "hi:r:u:p:e:q:s:k:t:c:i:v:f:d:x:")
    remoteIp = '172.19.85.209'
    mqUser = 'test'
    mqPasswd= 'jackFx_2019'
    exchange = 'G_FSC_0'
    queue = 'G_FSC_0'
    srcMqId = 'G_CAP_0:G_CAP_0'
    msgKey = 'conf_1565664911_33d22dc3'
    msgType = '14'
    channelName = '100000@58.240.254.106:25608'
    channelUuid = '000205c2'
    inviteContact = '<sip:100000@172.19.85.209:9080>'
    inviteFromUri = 'sip:172.19.85.209:9000'
    inviteFromDisplay = 'displayname'
    inviteRouteUri = 'sip:172.19.85.209:9000'
    
    for op, value in opts:
        if op == "-h":
            print (helpMsg)
            exit(0)
        elif op == "-r":
            remoteIp = value
        elif op == "-u":
            mqUser = value
        elif op == '-p':
            mqPasswd = value
        elif op == '-e':
            exchange = value
        elif op == '-q':
            queue = value
        elif op == '-s':
            srcMqId = value
        elif op == '-k':
            msgKey = value
        elif op == '-t':
            msgType = value
        elif op == '-c':
            channelName = value
        elif op == '-i':
            channelUuid = value
        elif op == '-v':
            inviteContact = value
        elif op == '-f':
            inviteFromUri = value
        elif op == '-d':
            inviteFromDisplay = value
        elif op == '-x':
            inviteRouteUri = value
    sendMsg(remoteIp, exchange, queue, mqUser, mqPasswd, srcMqId, msgKey, msgType, channelName, channelUuid, inviteContact, inviteFromUri, inviteFromDisplay, inviteRouteUri)

