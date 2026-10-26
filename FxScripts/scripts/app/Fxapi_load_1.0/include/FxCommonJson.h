#ifndef __EMIC_JSON_H__
#define __EMIC_JSON_H__

#include "json-c/json.h"
#include "json-c/json_object_private.h"


enum
{
    CR_JSONINT    = 1,
    CR_JSONSTR    = 2,
    CR_JSONINT64  = 3,
    CR_JSONOBJ    = 4,
    CR_JSONDOUBLE = 5,
};


int JsonObjectGetValue(
    struct json_object *obj,
    char               *key,
    int                 type,
    void               *data)
{
    if(NULL == obj || NULL == key)
    {
        return -1;
    }

    struct json_object *objvalue = NULL;
    int  intvalue = 0;
    long int64value = 0;
    const char *strvalue = NULL;

    objvalue = json_object_object_get(obj, key);
    if(NULL == objvalue)
    {
       return -1;
    }

    switch (type)
    {
        case CR_JSONINT:
            intvalue = json_object_get_int(objvalue);
            *(int *)data = intvalue;
            break;
        case CR_JSONSTR:
            strvalue = json_object_get_string(objvalue);
            if(strvalue != NULL)
            {
                strcpy(data, strvalue);
            }
            break;
        case CR_JSONINT64:
            int64value = json_object_get_int64(objvalue);
            *(long *)data = int64value;
            break;
    }

    return 0;
}

int JsonObjectAddValue(
    struct json_object *obj,
    char               *key,
    int                 type,
    void               *data)
{
    int intvalue = 0;
    const char *strvalue = NULL;
    unsigned long int64 = 0;
    double        dvalue;
    struct json_object *subobj = NULL;

    switch(type)
    {
        case CR_JSONINT:
            intvalue = *((int *)data);
            subobj = json_object_new_int(intvalue);
            break;
        case CR_JSONSTR:
            strvalue = (char *)data;
            if (0 == strlen(strvalue))
            {
                return -1;
            }
            subobj = json_object_new_string(strvalue);
            break;
        case CR_JSONINT64:
            int64 = *((unsigned long *)data);
            subobj = json_object_new_int64(int64);
            break;
        case CR_JSONDOUBLE:
            dvalue = *((double *)data);
            subobj = json_object_new_double(dvalue);
            break;
        case CR_JSONOBJ:
            subobj = (struct json_object *)data;
            break;
    }

    if(NULL == subobj)
    {
        return -1;
    }
    json_object_object_add(obj, key, subobj);
    return 0;
}





#endif
