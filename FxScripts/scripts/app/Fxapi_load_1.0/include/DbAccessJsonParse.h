
#ifndef __INCLUDE_DB_ACCESS_JSON_PARSE_H__
#define __INCLUDE_DB_ACCESS_JSON_PARSE_H__

#include "BaseCommChannel.h"
#include "DbAccessEncapsulation.h"
#include "json-c/json.h"
#include "json-c/json_object_private.h"

#define DB_ACCESS_JSON_PRASE  "DbAccessJsonParse"


typedef struct  _db_access_server_json_operation_ {
    int type;
    int (*ParseCallBack)(char *, char **, int*);
    int (*NewJsonCallBack)(char *, char **, int*);
}DB_ACCESS_SERVER_JSON_OPERATION;

#endif


