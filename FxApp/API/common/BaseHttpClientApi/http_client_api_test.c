#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/MemoryAllocFunctionDefinition.h"
#include "http_client_api.h"

static char post_data[] = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" 
"<callback>\n"
" <appId>b23abb6d451346efa13370172d1921ef</appId>\n"
" <fromClient>61207000000015</fromClient>\n"
" <to>15012345678</to>\n"
" <fromSerNum>4001234567</fromSerNum>\n"
" <toSerNum>075512345678</toSerNum>\n"
" <maxallowtime>910</maxallowtime>\n"
"</callback>";

static char json_data[] = 
"{"
"\"data\": {"
"\"telephone\": \"18651197988\","
"\"address\": \"mozhoudonglu\""
"}"
"}";


int main(int argc, char **argv)
{
    int ret;
    
    char method[16] = {0};
    char url[256] = {0};
    
    HTTP_RESPONSE_HEADER header_data = {0};
    HTTP_RESPONSE response_data = {0};
    
    HTTP_POST_SECTION *sections;
    HTTP_POST_SECTION *section;
    HTTP_POST *post = NULL;
    
    if(argc < 2)
    {
        printf("Useage : \n\thttp_client_api_test GET/POST/FILE url\n");
        return -1;
    }

    strncpy(method, argv[1], 16);
    strncpy(url, argv[2], 256);

    ret = HttpClientSetUpEnvironment();
    if(ret)
    {
        printf("HttpClientSetUpEnvironment error: %d\n", ret);
        return ret;
    }

    CURL *curl = HttpClientInitHandle();
    if(curl == NULL)
    {
        printf("HttpClientInitRequestHandle error: %d\n", ret);
        return -1;
    }

    if(strncmp("GET", method, sizeof(method)) == 0)
    {
        ret = HttpClientGetRequest(curl,
                                   url,
                                   20L,
                                   &header_data,
                                   &response_data,
                                   OnHttpResponseData);
        
        if(HTTP_CLIENT_RET_NO_ERROR == ret)
        {
            printf("Http GET response code: %d\n", header_data.response_code);
            printf("Content-Length: %ld\n", header_data.content_len);
            printf("Content-Type: %s\n", header_data.content_type);

            if(header_data.response_code == 200 && response_data.content)
            {
                printf("Http GET response content: \n%s\n", response_data.content);

                FxFree(response_data.content);
            }
        }        
    }
    else if(strncmp("POST", method, sizeof(method)) == 0)
    {
        ret = HttpClientPostRequest(curl, 
                                    url, 
                                    HTTP_HEADER_CONTENT_TYPE_XML,
                                    post_data, 
                                    10L, 
                                    &header_data,
                                    &response_data,
                                    OnHttpResponseData);        
        if(HTTP_CLIENT_RET_NO_ERROR == ret)
        {
            printf("Http POST response code: %d\n", header_data.response_code);

            printf("Content-Length: %ld\n", header_data.content_len);
            printf("Content-Type: %s\n", header_data.content_type);            

            if(header_data.response_code == 200 && response_data.content)
            {
                printf("Http POST response content: \n%s\n", response_data.content);

                FxFree(response_data.content);
            }
        }
    }
    else if(strncmp("FILE", method, sizeof(method)) == 0)
    {
        sections = (HTTP_POST_SECTION *)FxMalloc(sizeof(HTTP_POST_SECTION) * 3);

        section = sections;
        strncpy(section->name, "mobile", HTTP_SECTION_NAME_MAX_LENGTH);
        strncpy(section->content, "8032", HTTP_SECTION_CONTENT_MAX_LENGTH);
        
        section++;
        strncpy(section->name, "pwd", HTTP_SECTION_NAME_MAX_LENGTH);
        strncpy(section->content, "sPHxbU", HTTP_SECTION_CONTENT_MAX_LENGTH);

        section++;
        strncpy(section->name, "port", HTTP_SECTION_NAME_MAX_LENGTH);
        strncpy(section->content, "5090", HTTP_SECTION_CONTENT_MAX_LENGTH);

        post = MakeHttpPost(sections, 3, "Account.json", json_data);
        ret = HttpClientPostFileRequest(curl, 
                                        url, 
                                        10L, 
                                        post,
                                        &header_data,
                                        NULL,
                                        NULL);

        FxFree(sections);
        if(HTTP_CLIENT_RET_NO_ERROR == ret)
        {
            printf("Http POST response code: %d\n", header_data.response_code);

            if(header_data.response_code == 200 && response_data.content)
            {
                printf("Http POST file response content: \n%s\n", response_data.content);

                FxFree(response_data.content);
            }
        }        
    }

    HttpClientCleanUpHandle(curl);

    HttpClientCleanUpEnvironment();
    
    exit(0);
}



