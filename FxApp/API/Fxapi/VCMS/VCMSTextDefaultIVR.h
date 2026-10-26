//请以utf-8格式打开并保存此文件

#ifndef _VCMS_TEXT_DEFAULT_IVR_H_
#define _VCMS_TEXT_DEFAULT_IVR_H_

#include "BaseDefinition.h"
#include "FxapiBaseDefinition.h"

#define DEFAULT_IVR_FLOW "{\n"\
          "\"name\": \"默认呼入流程\",\n"\
          "\"voices\": {\n"\
          "          \"name\": \"语音\",\n"\
          "          \"voice\": [\n"\
          "                   {\n"\
          "                              \"label\": \"default_voice_prompt\",\n"\
          "                              \"name\": \"开场提示音\",\n"\
          "                              \"file_name\": \"default_voice_prompt.wav\",\n"\
          "                              \"size\": \"1024\",\n"\
          "                              \"time_duration\": \"10000\",\n"\
          "                              \"md5hash\": \"12234454\",\n"\
          "                              \"text\": \"您好，正在为您转接客服，请稍等\"\n"\
          "                    },\n"\
          "                    {\n"\
          "                              \"label\": \"default_all_busy_prompt\",\n"\
          "                              \"name\": \"客服全忙提示音\",\n"\
          "                              \"file_name\": \"default_all_busy_prompt.wav\",\n"\
          "                              \"size\": \"1024\",\n"\
          "                              \"time_duration\": \"10000\",\n"\
          "                              \"md5hash\": \"12234454\",\n"\
          "                              \"text\": \"客服全忙，请挂机\"\n"\
          "                    },\n"\
          "                    {\n"\
          "                              \"label\": \"default_queue_timeout_prompt\",\n"\
          "                              \"name\": \"排队超时提示音\",\n"\
          "                              \"file_name\": \"default_queue_timeout_prompt.wav\",\n"\
          "                              \"size\": \"1024\",\n"\
          "                              \"time_duration\": \"10000\",\n"\
          "                              \"md5hash\": \"12234454\",\n"\
          "                              \"text\": \"暂时无空闲客服，请挂机\"\n"\
          "                    },\n"\
          "                    {\n"\
          "                              \"label\": \"default_no_answer_prompt\",\n"\
          "                              \"name\": \"客服无响应提示音\",\n"\
          "                              \"file_name\": \"default_no_answer_prompt.wav\",\n"\
          "                              \"size\": \"1024\",\n"\
          "                              \"time_duration\": \"10000\",\n"\
          "                              \"md5hash\": \"12234454\",\n"\
          "                              \"text\": \"客服无法接听，请挂机\"\n"\
          "                    },\n"\
          "                    {\n"\
          "                              \"label\": \"default_ring_timeout_prompt\",\n"\
          "                              \"name\": \"振铃超时提示音\",\n"\
          "                              \"file_name\": \"default_ring_timeout_prompt.wav\",\n"\
          "                              \"size\": \"1024\",\n"\
          "                              \"time_duration\": \"10000\",\n"\
          "                              \"md5hash\": \"12234454\",\n"\
          "                              \"text\": \"客服正忙，请挂机\"\n"\
          "                    }\n"\
          "                    ]\n"\
          "},\n"\
          "\"nodetree\":[\n"\
          "          {\n"\
          "                    \"action\": \"Start\",\n"\
          "                    \"label\": \"default_ivr_start\",\n"\
          "                    \"name\": \"默认流程开始\",\n"\
          "                    \"event\": {\n"\
          "                              \"IvrStarted\": \"default_play\"\n"\
          "                    }\n"\
          "          },\n"\
          "          {\n"\
          "                    \"action\": \"Play\",\n"\
          "                    \"label\": \"default_play\",\n"\
          "                    \"name\": \"默认呼入欢迎提示音\",\n"\
          "                    \"parm\": {\n"\
          "                              \"VoiceId\": \"default_voice_prompt\",\n"\
          "                              \"AllowDigitTerminated\": \"1\"\n"\
          "                    },\n"\
          "                    \"event\": {\n"\
          "                              \"PlayFinished\": \"default_to_group\",\n"\
          "                              \"DigitTerminated\": \"default_digit\"\n"\
          "                    }\n"\
          "          },\n"\
          "          {\n"\
          "                    \"action\": \"Digit\",\n"\
          "                    \"label\": \"default_digit\",\n"\
          "                    \"name\": \"默认收号\",\n"\
          "                    \"parm\": {\n"\
          "                              \"TimeDuration\": \"10000\",\n"\
          "                              \"DigitNum\": \"4\"\n"\
          "                    },\n"\
          "                    \"event\": {\n"\
          "                              \"TimeOut\": \"default_to_group\",\n"\
          "                              \"GetFinished\": \"default_to_group\"\n"\
          "                    }\n"\
          "          },\n"\
          "          {\n"\
          "                    \"action\": \"ToGroup\",\n"\
          "                    \"label\": \"default_to_group\",\n"\
          "                    \"name\": \"默认转组\",\n"\
          "                    \"parm\": {\n"\
          "                              \"Gid\": \"1\"\n"\
          "                    },\n"\
          "                    \"event\": {\n"\
          "                              \"TransFinished\": \"default_ivr_over\",\n"\
          "                              \"AllBusySeat\": \"default_all_busy_play\",\n"\
          "                              \"QueueTimeOut\": \"default_queue_timeout_play\",\n"\
          "                              \"NoAnswerSeat\": \"default_no_answer_play\",\n"\
          "                              \"RingTimeout\": \"default_ring_timeout_play\"\n"\
          "                    }\n"\
          "          },\n"\
          "          {\n"\
          "                    \"action\": \"Play\",\n"\
          "                    \"label\": \"default_all_busy_play\",\n"\
          "                    \"name\": \"默认坐席全忙提示音\",\n"\
          "                    \"parm\": {\n"\
          "                              \"VoiceId\": \"default_all_busy_prompt\"\n"\
          "                    },\n"\
          "                    \"event\": {\n"\
          "                              \"PlayFinished\": \"default_ivr_over\"\n"\
          "                    }\n"\
          "          },\n"\
          "          {\n"\
          "                    \"action\": \"Play\",\n"\
          "                    \"label\": \"default_queue_timeout_play\",\n"\
          "                    \"name\": \"默认排队超时提示音\",\n"\
          "                    \"parm\": {\n"\
          "                              \"VoiceId\": \"default_queue_timeout_prompt\"\n"\
          "                    },\n"\
          "                    \"event\": {\n"\
          "                              \"PlayFinished\": \"default_ivr_over\"\n"\
          "                    }\n"\
          "          },\n"\
          "          {\n"\
          "                    \"action\": \"Play\",\n"\
          "                    \"label\": \"default_no_answer_play\",\n"\
          "                    \"name\": \"默认无坐席响应提示音\",\n"\
          "                    \"parm\": {\n"\
          "                              \"VoiceId\": \"default_no_answer_prompt\"\n"\
          "                    },\n"\
          "                    \"event\": {\n"\
          "                              \"PlayFinished\": \"default_ivr_over\"\n"\
          "                    }\n"\
          "          },\n"\
          "          {\n"\
          "                    \"action\": \"Play\",\n"\
          "                    \"label\": \"default_ring_timeout_play\",\n"\
          "                    \"name\": \"默认振铃超时提示音\",\n"\
          "                    \"parm\": {\n"\
          "                              \"VoiceId\": \"default_ring_timeout_prompt\"\n"\
          "                    },\n"\
          "                    \"event\": {\n"\
          "                              \"PlayFinished\": \"default_ivr_over\"\n"\
          "                    }\n"\
          "          },\n"\
          "          {\n"\
          "                    \"action\": \"Over\",\n"\
          "                    \"label\": \"default_ivr_over\",\n"\
          "                    \"name\": \"流程结束\"\n"\
          "          }\n"\
          "]\n"\
          "}\n"

#endif	/* _VCMS_TEXT_H_ */
