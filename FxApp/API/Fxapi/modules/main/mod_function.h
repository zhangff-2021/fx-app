/*
 *  mod_function.h
 */
#ifndef __INCLUDE_MAIN_MOD_FUNCTION_H__
#define __INCLUDE_MAIN_MOD_FUNCTION_H__

#include "FxapiBaseDefinition.h"
#include "mod_common.h"

#define MODULE_API_MAIN_ACCOUNT_AUTH_MODE   0x01
#define MODULE_API_SUB_ACCOUNT_AUTH_MODE    0x02

//enum_api_function mod_api_function(char *funcName, int *auth_mode);
mod_function_info *GetModuleApiFunctionInfo(char *funcName);

#endif
