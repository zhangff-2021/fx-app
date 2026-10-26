/*
 *  Server header file for DbAccess function BaseControl: DbAccessBaseControl.h
 */
#ifndef __DB_ACCESS_BaseControl_H__
#define __DB_ACCESS_BaseControl_H__

#include "db_api.h"

int DbServerChannelBaseControl(MYSQL *pDb, char *src_data, char **ret_data, int *ret_len);

#endif

