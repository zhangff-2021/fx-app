
#ifndef __INCLUDE_CCMS_JSON_DATA_H__
#define __INCLUDE_CCMS_JSON_DATA_H__
#include "json-c/json.h"
#include "json-c/json_object_private.h"

int CCMSPaserRecvExternalData(int msgType,char *msg_buf,
    unsigned long *seid,unsigned long *eid,
    char *msgChannelName,char *msgChannelId,fx_msg_body_t *msg_body);

#endif /*__INCLUDE_CCMS_JSON_DATA_H__*/

