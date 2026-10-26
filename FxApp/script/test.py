# -*- coding: utf-8 -*-
#!/usr/bin/env python
import pika
import json
import time
import sys, getopt
import random
import string
import jieba
import numpy as np

def get_word_vector(s1,s2):
    """
    :param s1: 句子1
    :param s2: 句子2
    :return: 返回句子的余弦相似度
    """
    # 分词
    cut1 = jieba.cut(s1)
    cut2 = jieba.cut(s2)
    list_word1 = (','.join(cut1)).split(',')
    list_word2 = (','.join(cut2)).split(',')

    # 列出所有的词,取并集
    key_word = list(set(list_word1 + list_word2))
    # 给定形状和类型的用0填充的矩阵存储向量
    word_vector1 = np.zeros(len(key_word))
    word_vector2 = np.zeros(len(key_word))

    # 计算词频
    # 依次确定向量的每个位置的值
    for i in range(len(key_word)):
        # 遍历key_word中每个词在句子中的出现次数
        for j in range(len(list_word1)):
            if key_word[i] == list_word1[j]:
                word_vector1[i] += 1
        for k in range(len(list_word2)):
            if key_word[i] == list_word2[k]:
                word_vector2[i] += 1

    # 输出向量
    print(word_vector1)
    print(word_vector2)
    return word_vector1, word_vector2

def cos_dist(vec1,vec2):
    """
    :param vec1: 向量1
    :param vec2: 向量2
    :return: 返回两个向量的余弦相似度
    """
    dist1=float(np.dot(vec1,vec2)/(np.linalg.norm(vec1)*np.linalg.norm(vec2)))
    return dist1

def Jaccrad(model, reference):
    terms_reference= jieba.cut(reference)
    terms_model= jieba.cut(model)
    grams_reference = set(terms_reference)
    grams_model = set(terms_model)
    temp=0
    for i in grams_reference:
        if i in grams_model:
            temp=temp+1
    fenmu=len(grams_model)+len(grams_reference)-temp
    jaccard_coefficient=float(temp/fenmu)
    return jaccard_coefficient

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
        "Msg-Name": "Asr-Control",
        "Msg-Addr": froms,
        "Call-Conf": msgKey,
        "Channel-Name": channelName,
        "Channel-Uuid": channelUuid,
        "Control-Act": inviteContact,
        }

    sendJsonDataToMQ(remoteIp, exchanges, queueName, mqUser, mqPasswd, keys, froms, mes_type, data)

#if mes_type == 3:
#data = {"Msg-Name": "Call-Control","Msg-Addr": srcMqId,"Call-Conf": msgKey,"Channel-Name": channelName,"Channel-Uuid": channelUuid,"Control-Act": inviteRouteUri}
#elif mes_type == 4:
#data = {"Msg-Name": "Media-Control","Msg-Addr": srcMqId,"Call-Conf": msgKey,"Channel-Name": channelName,"Channel-Uuid": channelUuid,"Control-Act": inviteRouteUri,"Peer-Uuid": inviteContact}	

if __name__ == "__main__":
   opts, args = getopt.getopt(sys.argv[1:], "hi:a:b:")
   a = ""
   b = ""   
   for op, value in opts:
      if op == "-a":
         a = value
      elif op == "-b":
         b = value
   #jaccard_coefficient=Jaccrad(a,b)
   #print(jaccard_coefficient)
   vec1,vec2=get_word_vector(a,b)
   dist1=cos_dist(vec1,vec2)
   print(dist1)

