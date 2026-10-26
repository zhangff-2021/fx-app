
#ifndef __INCLUDE_ECMS_JSON_DATA_H__
#define __INCLUDE_ECMS_JSON_DATA_H__
#include "json-c/json.h"
#include "json-c/json_object_private.h"

int ParseECMSRecvExternalData(int msgType,char *msg_buf,char *msgChannelName,char *msgChannelId,fx_msg_body_t *msg_body);

#endif /*__INCLUDE_ECMS_JSON_DATA_H__*/

