#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../include/MemoryAllocFunctionDefinition.h"
#include "http_client_api.h"


int HttpClientSetUpEnvironment()
{
    if(CURLE_OK != curl_global_init(CURL_GLOBAL_ALL))
        return HTTP_CLIENT_RET_CURL_ERROR; 
    else
        return HTTP_CLIENT_RET_NO_ERROR; 
}

void HttpClientCleanUpEnvironment()
{
    curl_global_cleanup();
}

CURL *HttpClientInitHandle()
{
    return curl_easy_init();
}

void HttpClientCleanUpHandle(CURL *curl_handle)
{
    curl_easy_cleanup(curl_handle);
}

HTTP_POST* MakeHttpPost(HTTP_POST_SECTION *sections, int count, const char *filename, const char *buffer)
{
    int i;
    HTTP_POST_SECTION *section;
    HTTP_POST *post = NULL;
    HTTP_POST *last = NULL;
    
    if(filename == NULL || buffer == NULL)
        return NULL;

    section = sections;
    for(i = 0; i < count; i++, section++)
    {
         curl_formadd(&post, &last, CURLFORM_COPYNAME, section->name,
                      CURLFORM_COPYCONTENTS, section->content, CURLFORM_END);
    }

    if(filename && buffer)
         curl_formadd(&post, &last, 
                      CURLFORM_COPYNAME, "file",
                      CURLFORM_BUFFER, filename,
                      CURLFORM_CONTENTTYPE, "text/json",
                      CURLFORM_BUFFERPTR, buffer, 
                      CURLFORM_END);
    return post;
}

HTTP_POST* MakeCrHttpPost(HTTP_POST_SECTION *sections, int count, const char *filename, const char *buffer)
{
    int i;
    HTTP_POST_SECTION *section;
    HTTP_POST *post = NULL;
    HTTP_POST *last = NULL;
    
    if(filename == NULL || buffer == NULL)
        return NULL;

    section = sections;
    for(i = 0; i < count; i++, section++)
    {
         curl_formadd(&post, &last, CURLFORM_COPYNAME, section->name,
                      CURLFORM_COPYCONTENTS, section->content, CURLFORM_END);
    }

    if(filename && buffer)
         curl_formadd(&post, &last, 
                      CURLFORM_COPYNAME, "json_file",
                      CURLFORM_BUFFER, filename,
                      CURLFORM_CONTENTTYPE, "text/json",
                      CURLFORM_BUFFERPTR, buffer, 
                      CURLFORM_END);
    return post;
}



HTTP_POST* MakeCmFileHttpPost(HTTP_POST_SECTION *sections, int count, const char *filename, const char *buffer, size_t size, const char *file_type)
{
    int i;
    HTTP_POST_SECTION *section;
    HTTP_POST *post = NULL;
    HTTP_POST *last = NULL;
    
    if(filename == NULL || buffer == NULL)
        return NULL;

    section = sections;
    for(i = 0; i < count; i++, section++)
    {
         curl_formadd(&post, &last, CURLFORM_COPYNAME, section->name,
                      CURLFORM_COPYCONTENTS, section->content, CURLFORM_END);
    }

    if(filename && buffer)
         curl_formadd(&post, &last, 
                      CURLFORM_COPYNAME, "file",
                      CURLFORM_BUFFER, filename,
                      CURLFORM_BUFFERPTR, buffer, 
                      CURLFORM_CONTENTTYPE, file_type,
                      CURLFORM_BUFFERLENGTH,size,
                      CURLFORM_END);
    return post;
}


HTTP_POST *MakeFilePost(HTTP_POST_SECTION *sections, int count, const char *filePath)
{
    HTTP_POST *formpost = NULL;
    HTTP_POST *lastptr = NULL;
    HTTP_POST_SECTION *section;
    char filename[HTTP_FILE_PATH_MAX_LEN];
    int i;
    char *index;

    if(NULL == filePath || NULL == sections)
        return NULL;

    index = strrchr(filePath, '/');
    if(index)
    {
        snprintf(filename, sizeof(filename), "%s", index + 1);
    }
    else
    {
        snprintf(filename, sizeof(filename), "%s", filePath);
    }

     section = sections;
     for(i = 0; i < count; i++, section++)
     {
          curl_formadd(&formpost, &lastptr, 
                       CURLFORM_COPYNAME, section->name,
                       CURLFORM_COPYCONTENTS, section->content,
                       CURLFORM_END);
     }

     curl_formadd(&formpost,
                  &lastptr,
                  CURLFORM_COPYNAME, "uploadvoicefile",
                  CURLFORM_CONTENTTYPE, HTTP_CONTENT_TYPE_AUDIO_WAV,
                  CURLFORM_BUFFER, filename,
                  CURLFORM_FILE, filePath,
                  CURLFORM_END);

     return formpost;
}


HTTP_POST *MakeCsvFilePost(HTTP_POST_SECTION *sections, int count, const char *filePath)
{
    HTTP_POST *formpost = NULL;
    HTTP_POST *lastptr = NULL;
    HTTP_POST_SECTION *section;
    char filename[HTTP_FILE_PATH_MAX_LEN];
    int i;
    char *index;

    if(NULL == filePath || NULL == sections)
        return NULL;

    index = strrchr(filePath, '/');
    if(index)
    {
        snprintf(filename, sizeof(filename), "%s", index + 1);
    }
    else
    {
        snprintf(filename, sizeof(filename), "%s", filePath);
    }

     section = sections;
     for(i = 0; i < count; i++, section++)
     {
          curl_formadd(&formpost, &lastptr, 
                       CURLFORM_COPYNAME, section->name,
                       CURLFORM_COPYCONTENTS, section->content,
                       CURLFORM_END);
     }

     curl_formadd(&formpost,
                  &lastptr,
                  CURLFORM_COPYNAME, "uploadcsvfile",
                  CURLFORM_CONTENTTYPE, HTTP_HEADER_ACCEPT_CSV,
                  CURLFORM_BUFFER, filename,
                  CURLFORM_FILE, filePath,
                  CURLFORM_END);

     return formpost;
}



size_t HttpHeaderFunction(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    HTTP_RESPONSE_HEADER *header_data = (HTTP_RESPONSE_HEADER *)userdata;
    if(header_data)
    {
        sscanf(ptr, "Content-Length: %ld\n", &(header_data->content_len));

        sscanf(ptr, "Content-Type: %s\n", header_data->content_type);
    }

    return size * nmemb;
}


size_t OnHttpResponseData(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    size_t get_size, final_size, buf_add;    
    int buf_num;
    HTTP_RESPONSE *response_data;
    if(NULL == ptr || NULL == userdata)
    {
        return 0;
    }
    
    response_data = (HTTP_RESPONSE *)userdata;
    if(response_data == NULL)
    {
        return 0;
    }
    
    buf_num = 0;
    buf_add = 0;
    get_size = size * nmemb;
    final_size  = response_data->size + get_size;
        
    if(final_size >= response_data->buf_size)
    {
        buf_num = (final_size - response_data->buf_size) / HTTP_HEADER_BUFFER_LENGTH + 1;
        buf_add = buf_num * HTTP_HEADER_BUFFER_LENGTH;
        
        response_data->content = FxRealloc(response_data->content, response_data->buf_size + buf_add);      

        response_data->buf_size += buf_add;
    }
    
    memcpy(response_data->content + response_data->size, ptr, get_size);
    *(response_data->content + final_size) = 0;
    response_data->size = final_size;
    
    return get_size;
}


int HttpClientGetRequest(CURL           *handle,
                         unsigned char  *url,
                         unsigned long  TimeOut,
                         HTTP_RESPONSE_HEADER *header_data,
                         void           *response_data, 
                         size_t (*write_callback)(void *, size_t , size_t , void *))
{
    int return_value = 0;
    CURLcode ret;
    CURL *curl_handle = NULL;
    
    if(NULL == url || NULL == header_data)
    {
        return HTTP_CLIENT_RET_PARAMETER_ERROR;
    }

    if(NULL == handle)
    {
        curl_handle = curl_easy_init();
    }
    else
    {
        curl_handle = handle;
        curl_easy_reset(curl_handle);
    }
    
    if(curl_handle) 
    {
        curl_easy_setopt(curl_handle, CURLOPT_CUSTOMREQUEST, "GET");
        curl_easy_setopt(curl_handle, CURLOPT_URL, url);
        curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
        curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
        /*curl_easy_setopt(curl_handle, CURLOPT_HEADER, 1L);*/
        
        curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);

        if(strncmp((char *)url, "https", strlen("https")) == 0)
        {        
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L); 
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);         
        }        
        
        if(response_data)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);

        if(write_callback)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);            

        ret = curl_easy_perform(curl_handle);
        if(CURLE_OK != ret)
        {
            return_value = ret; 
            goto nomal_exist;
        }
        
        ret = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &(header_data->response_code));
        if(CURLE_OK != ret)
        {
            return_value = ret; 
            goto nomal_exist;
        }
    }
    else
    {
            return_value = HTTP_CLIENT_RET_CURL_ERROR; 
            goto nomal_exist;
    }

nomal_exist:
    if(NULL == handle)
    {
        curl_easy_cleanup(curl_handle);
    }

    return return_value;
}

int HttpSpiPostRequest(CURL *handle,
        unsigned char *url,
        char *clientId,
        char *clientSecret,
        char *postdata,
        unsigned long TimeOut,
        HTTP_RESPONSE_HEADER   *header_data,  
        void                   *response_data,
        size_t (*write_callback)(void *, size_t , size_t , void *))
{
    int return_value = HTTP_CLIENT_RET_NO_ERROR;
    CURLcode ret;
    CURL *curl_handle = NULL;
    long len;
    struct curl_slist *headerlist = NULL;
    char tmp[128];

    if(NULL == url || NULL == header_data ||NULL == clientId || NULL == clientSecret)
    {
        return HTTP_CLIENT_RET_PARAMETER_ERROR; 
    }

    memset(tmp, 0, sizeof(tmp));
    sprintf(tmp, "ClientId: %s", clientId);
    headerlist = curl_slist_append(headerlist, tmp);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }
    
    memset(tmp, 0, sizeof(tmp));
    sprintf(tmp, "ClientSecret: %s", clientSecret);
    headerlist = curl_slist_append(headerlist, tmp);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }
    headerlist = curl_slist_append(headerlist, HTTP_HEADER_CONTENT_TYPE_FORM);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }
    headerlist = curl_slist_append(headerlist, HTTP_HEADER_ACCEPT_JSON);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }
    if(NULL == handle)
    {
        curl_handle = curl_easy_init();
    }
    else
    {
        curl_handle = handle;
        curl_easy_reset(curl_handle);
    }

    if(curl_handle) 
    {
        curl_easy_setopt(curl_handle, CURLOPT_POST, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_URL, url);
        curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
        curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
        curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);  

        if(strncmp((char *)url, "https", strlen("https")) == 0)
        {
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L);
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);
        }
        if(response_data)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);

        if(write_callback)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);    

        if(postdata)
        {
            len = strlen(postdata);
            curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDSIZE, len);
            curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDS, postdata);
        }

        ret = curl_easy_perform(curl_handle);
        if(CURLE_OK != ret)
        {
            return_value = ret; 
            goto nomal_exist;
        }

        ret = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &header_data->response_code);
        if(CURLE_OK != ret)
        {
            return_value = HTTP_CLIENT_RET_GETINFO_ERROR; 
            goto nomal_exist;
        }
    }
    else
    {
        return_value = HTTP_CLIENT_RET_CURL_ERROR; 
        goto nomal_exist;
    }

nomal_exist:
    curl_slist_free_all(headerlist);
    if(NULL == handle)
    {
        curl_easy_cleanup(curl_handle);
    }
    return return_value;
}

int HttpClientPostRequest(CURL                   *handle,
                          unsigned char          *url,
                          char                   *content_type,
                          char                   *postdata,
                          unsigned long          TimeOut,
                          HTTP_RESPONSE_HEADER   *header_data,  
                          void                   *response_data,
                          size_t (*write_callback)(void *, size_t , size_t , void *))
{
    int return_value = HTTP_CLIENT_RET_NO_ERROR;
    CURLcode ret;
    CURL *curl_handle = NULL;
    long len;
    struct curl_slist *headerlist = NULL;
    
    if(NULL == url || NULL == header_data)
    {
        return HTTP_CLIENT_RET_PARAMETER_ERROR; 
    }
    
    if((NULL != content_type) &&  (0 == strcmp(content_type, HTTP_HEADER_ACCEPT_JSON)))
    {
        headerlist = curl_slist_append(headerlist, HTTP_HEADER_ACCEPT_JSON);
        if(NULL == headerlist)
        {
            return HTTP_CLIENT_RET_HEADER_ERROR; 
        }

        headerlist = curl_slist_append(headerlist, HTTP_HEADER_CONTENT_TYPE_JSON);
        if(NULL == headerlist)
        {
            curl_slist_free_all(headerlist);
            return HTTP_CLIENT_RET_HEADER_ERROR; 
        }
    }
    else if((NULL != content_type) && (0 == strcmp(content_type, HTTP_HEADER_ACCEPT_XML)))
    {
        headerlist = curl_slist_append(headerlist, HTTP_HEADER_ACCEPT_XML);
        if(NULL == headerlist)
        {
            return HTTP_CLIENT_RET_HEADER_ERROR; 
        }

        headerlist = curl_slist_append(headerlist, HTTP_HEADER_CONTENT_TYPE_XML);
        if(NULL == headerlist)
        {
            curl_slist_free_all(headerlist);
            return HTTP_CLIENT_RET_HEADER_ERROR; 
        }
    }
    else
    {
        headerlist = curl_slist_append(headerlist, HTTP_HEADER_ACCEPT_XML);
        if(NULL == headerlist)
        {
            return HTTP_CLIENT_RET_HEADER_ERROR; 
        }

        if(content_type)
        {
            headerlist = curl_slist_append(headerlist, content_type);
            if(NULL == headerlist)
            {
                curl_slist_free_all(headerlist);
                return HTTP_CLIENT_RET_HEADER_ERROR; 
            }
        }
    }
    
    if(NULL == handle)
    {
        curl_handle = curl_easy_init();
    }
    else
    {
        curl_handle = handle;
        curl_easy_reset(curl_handle);
    }    
    
    if(curl_handle) 
    {
        curl_easy_setopt(curl_handle, CURLOPT_POST, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_URL, url);
        curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
        curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
        curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);  

        if(strncmp((char *)url, "https", strlen("https")) == 0)
        {        
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L); 
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);         
        }

        if(response_data)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);

        if(write_callback)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);    
        
        if(postdata)
        {
            len = strlen(postdata);
            curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDSIZE, len);
            curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDS, postdata);
        }
        
        ret = curl_easy_perform(curl_handle);
        if(CURLE_OK != ret)
        {
            return_value = ret; 
            goto nomal_exist;
        }
        
        ret = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &header_data->response_code);
        if(CURLE_OK != ret)
        {
            return_value = HTTP_CLIENT_RET_GETINFO_ERROR; 
            goto nomal_exist;
        }
    }
    else
    {
            return_value = HTTP_CLIENT_RET_CURL_ERROR; 
            goto nomal_exist;
    }

nomal_exist:
    curl_slist_free_all(headerlist);
    if(NULL == handle)
    {
        curl_easy_cleanup(curl_handle);
    }

    return return_value;
}

int HttpClientPostRequestWithAuthorization(CURL                   *handle,
                                          unsigned char          *url,
                                          char                   *content_type,
                                          char                   *authorization,
                                          char                   *postdata,
                                          unsigned long          TimeOut,
                                          HTTP_RESPONSE_HEADER   *header_data,  
                                          void                   *response_data,
                                          size_t (*write_callback)(void *, size_t , size_t , void *))
{
    int return_value = HTTP_CLIENT_RET_NO_ERROR;
    CURLcode ret;
    CURL *curl_handle = NULL;
    long len;
    struct curl_slist *headerlist = NULL;
    
    if(NULL == url || NULL == header_data)
    {
        return HTTP_CLIENT_RET_PARAMETER_ERROR; 
    }
    
    if((NULL != content_type) &&  (0 == strcmp(content_type, HTTP_HEADER_CONTENT_TYPE_JSON)))
    {
        headerlist = curl_slist_append(headerlist, HTTP_HEADER_ACCEPT_JSON);
        if(NULL == headerlist)
        {
            return HTTP_CLIENT_RET_HEADER_ERROR; 
        }

        headerlist = curl_slist_append(headerlist, HTTP_HEADER_CONTENT_TYPE_JSON);
        if(NULL == headerlist)
        {
            curl_slist_free_all(headerlist);
            return HTTP_CLIENT_RET_HEADER_ERROR; 
        }
    }
    else if((NULL != content_type) && (0 == strcmp(content_type, HTTP_HEADER_CONTENT_TYPE_XML)))
    {
        headerlist = curl_slist_append(headerlist, HTTP_HEADER_ACCEPT_XML);
        if(NULL == headerlist)
        {
            return HTTP_CLIENT_RET_HEADER_ERROR; 
        }

        headerlist = curl_slist_append(headerlist, HTTP_HEADER_CONTENT_TYPE_XML);
        if(NULL == headerlist)
        {
            curl_slist_free_all(headerlist);
            return HTTP_CLIENT_RET_HEADER_ERROR; 
        }
    }
    else
    {
        headerlist = curl_slist_append(headerlist, HTTP_HEADER_ACCEPT_XML);
        if(NULL == headerlist)
        {
            return HTTP_CLIENT_RET_HEADER_ERROR; 
        }

        if(content_type)
        {
            headerlist = curl_slist_append(headerlist, content_type);
            if(NULL == headerlist)
            {
                curl_slist_free_all(headerlist);
                return HTTP_CLIENT_RET_HEADER_ERROR; 
            }
        }
    }
    headerlist = curl_slist_append(headerlist, authorization);
    if (NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR;  
    }
    
    if(NULL == handle)
    {
        curl_handle = curl_easy_init();
    }
    else
    {
        curl_handle = handle;
        curl_easy_reset(curl_handle);
    }    
    
    if(curl_handle) 
    {
        curl_easy_setopt(curl_handle, CURLOPT_POST, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_URL, url);
        curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
        curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
        curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);  

        if(strncmp((char *)url, "https", strlen("https")) == 0)
        {        
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L); 
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);         
        }

        if(response_data)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);

        if(write_callback)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);    
        
        if(postdata)
        {
            len = strlen(postdata);
            curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDSIZE, len);
            curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDS, postdata);
        }
        
        ret = curl_easy_perform(curl_handle);
        if(CURLE_OK != ret)
        {
            return_value = ret; 
            goto nomal_exist;
        }
        
        ret = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &header_data->response_code);
        if(CURLE_OK != ret)
        {
            return_value = HTTP_CLIENT_RET_GETINFO_ERROR; 
            goto nomal_exist;
        }
    }
    else
    {
            return_value = HTTP_CLIENT_RET_CURL_ERROR; 
            goto nomal_exist;
    }

nomal_exist:
    curl_slist_free_all(headerlist);
    if(NULL == handle)
    {
        curl_easy_cleanup(curl_handle);
    }

    return return_value;
}

int HttpClientPostFileRequest(CURL                    *handle,
                              unsigned char           *url,
                              unsigned long           TimeOut,
                              HTTP_POST               *post,
                              HTTP_RESPONSE_HEADER    *header_data,
                              void                    *response_data,
                              size_t (*write_callback)(void *, size_t , size_t , void *))
{
    int ret = HTTP_CLIENT_RET_NO_ERROR;
    CURLcode curl_code;
    CURL *curl_handle = NULL;
    struct curl_slist *headerlist = NULL;
    
    if(NULL == url || NULL == header_data)
    {
        return HTTP_CLIENT_RET_PARAMETER_ERROR; 
    }
    
    headerlist = curl_slist_append(headerlist, HTTP_HEADER_EXPECT);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }
    
    if(NULL == handle)
    {
        curl_handle = curl_easy_init();
    }
    else
    {
        curl_handle = handle;
        curl_easy_reset(curl_handle);
    }    

    if(curl_handle) 
    {
        curl_easy_setopt(curl_handle, CURLOPT_POST, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_URL, url);
        curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
        curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
        curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);  

        if(strncmp((char *)url, "https", strlen("https")) == 0)
        {        
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L); 
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);         
        }

        if(post)
            curl_easy_setopt(curl_handle, CURLOPT_HTTPPOST, post);

        if(response_data)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);

        if(write_callback)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);
        
        curl_code = curl_easy_perform(curl_handle);
        if(CURLE_OK != curl_code)
        {
            ret = curl_code; 
            goto nomal_exist;
        }
        curl_code = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &header_data->response_code);
        if(CURLE_OK != curl_code)
        {
            ret = curl_code; 
            goto nomal_exist;
        }            
    }
    else
    {
        ret = HTTP_CLIENT_RET_CURL_ERROR;
        goto nomal_exist;
    }

nomal_exist:
    curl_slist_free_all(headerlist);
    
    if(post)
        curl_formfree(post);
    
    if(NULL == handle)
    {
        curl_easy_cleanup(curl_handle);
    }

    return ret;
}    


int HttpClientDownloadFile(CURL           *handle,
                           unsigned char  *url,
                           unsigned long  TimeOut,
                           const char     *filepath,
                           HTTP_RESPONSE_HEADER   *header_data)
{
    int ret = 0;
    FILE *file = NULL;
    if(NULL == filepath)
    {
        return HTTP_CLIENT_RET_PARAMETER_ERROR;
    }
    file = fopen(filepath, "w");
    if (file == NULL) 
    {
        return HTTP_CLIENT_RET_OPEN_FILE_ERROR;
    }

    ret = HttpClientGetRequest(handle,
                               url,
                               TimeOut,
                               header_data, 
                               file, 
                               NULL);
    fclose(file);
    return ret;
}

int HttpClientUploadFile(CURL           *handle,
                         unsigned char  *url,
                         unsigned long  TimeOut,
                         const char     *filepath,
                         long           *response_code, 
                         HTTP_RESPONSE   *response_headers)
{
    struct curl_httppost *firstitem = NULL;
    struct curl_httppost *lastitem = NULL;
    int ret = 0;
    HTTP_RESPONSE_HEADER header_data;
    if(NULL == filepath || access(filepath, 0)) 
    {
        return HTTP_CLIENT_RET_PARAMETER_ERROR;
    }

    UNUSED_ARG(response_code);
    UNUSED_ARG(response_headers);
    
    if(0 != curl_formadd(&firstitem,
                         &lastitem,
                         CURLFORM_COPYNAME, "file",
                         CURLFORM_FILE, filepath,
                         CURLFORM_END))
    {
        curl_formfree(firstitem);
        return HTTP_CLIENT_RET_CURL_ERROR;
    }
    
    ret = HttpClientPostRequest(handle,
                                url,
                                NULL,
                                NULL,
                                TimeOut,
                                &header_data,
                                NULL,
                                NULL);
    curl_formfree(firstitem);
    return ret;
}

int HttpClientDeleteRequest(CURL           *handle,
                            unsigned char  *url,
                            unsigned long  TimeOut,
                            long           *response_code, 
                            HTTP_RESPONSE  *response_headers)
{
    int return_value = HTTP_CLIENT_RET_NO_ERROR;
    CURLcode ret;
    CURL *curl_handle = NULL;
    struct curl_slist *headerlist = NULL;
    if(NULL == url || NULL == response_code)
    {
        return HTTP_CLIENT_RET_PARAMETER_ERROR;
    }
    headerlist = curl_slist_append(headerlist, HTTP_HEADER_KEEP_ALIVE);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_CURL_ERROR;
    }
    
    if(NULL == handle)
    {
        curl_handle = curl_easy_init();
    }
    else
    {
        curl_handle = handle;
        curl_easy_reset(curl_handle);
    }
    if(curl_handle) 
    {
        curl_easy_setopt(curl_handle, CURLOPT_CUSTOMREQUEST, "DELETE");
        curl_easy_setopt(curl_handle, CURLOPT_URL, url);
        curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
        curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
        curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);

        if(response_headers)
        {
            curl_easy_setopt( curl_handle, CURLOPT_HEADERFUNCTION, OnHttpResponseData);
            curl_easy_setopt( curl_handle, CURLOPT_HEADERDATA, response_headers);
        }

        ret = curl_easy_perform(curl_handle);
        if(CURLE_OK != ret)
        {
            return_value = HTTP_CLIENT_RET_CURL_ERROR; 
            goto nomal_exist;
        }
        ret = curl_easy_getinfo( curl_handle, CURLINFO_RESPONSE_CODE, response_code);
        if(CURLE_OK != ret)
        {
            return_value = HTTP_CLIENT_RET_CURL_ERROR; 
            goto nomal_exist;
        }
    }
    else
    {
            return_value = HTTP_CLIENT_RET_CURL_ERROR; 
            goto nomal_exist;
    }

nomal_exist:
    curl_slist_free_all(headerlist);
    if(NULL == handle)
    {
        curl_easy_cleanup(curl_handle);
    }
    if(return_value)
    {
        if(response_headers)
        {
            FxFree(response_headers->content);
            response_headers->content = NULL;
        }
    }
    return return_value;
}


int HttpClientCmPostRequest(CURL                   *handle,
                            unsigned char          *url,
                            unsigned char          *keyname,
                            unsigned char          *signature,
                            unsigned long           timestamp,
                            unsigned char          *nonce,
                            char                   *postdata,
                            unsigned long          TimeOut,
                            HTTP_RESPONSE_HEADER   *header_data,
                            void                   *response_data,
                            size_t (*write_callback)(void *, size_t , size_t , void *))
{
    int return_value = HTTP_CLIENT_RET_NO_ERROR;
    CURLcode ret;
    CURL *curl_handle = NULL;
    long len;
    struct curl_slist *headerlist = NULL;
    char headerParam[128] = {0};
    
    if(NULL == url || NULL == header_data)
    {
        return HTTP_CLIENT_RET_PARAMETER_ERROR; 
    }

    headerlist = curl_slist_append(headerlist, HTTP_HEADER_SOURCE);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    sprintf(headerParam,"keyname:%s",keyname);
    headerlist = curl_slist_append(headerlist, headerParam);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    headerlist = curl_slist_append(headerlist, HTTP_HEADER_AUTH_TYPE);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    sprintf(headerParam,"signature:%s",signature);
    headerlist = curl_slist_append(headerlist, headerParam);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }
    
    sprintf(headerParam,"timestamp:%lu",timestamp);
    headerlist = curl_slist_append(headerlist, headerParam);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    sprintf(headerParam,"nonce:%s",nonce);
    headerlist = curl_slist_append(headerlist, headerParam);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    
    if(NULL == handle)
    {
        curl_handle = curl_easy_init();
    }
    else
    {
        curl_handle = handle;
        curl_easy_reset(curl_handle);
    }    
    
    if(curl_handle) 
    {
        curl_easy_setopt(curl_handle, CURLOPT_POST, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_URL, url);
        curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
        curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
        curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);  

        if(strncmp((char *)url, "https", strlen("https")) == 0)
        {        
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L); 
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);         
        }

        if(response_data)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);

        if(write_callback)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);    
        
        if(postdata)
        {
            len = strlen(postdata);
            curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDSIZE, len);
            curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDS, postdata);
        }
        
        ret = curl_easy_perform(curl_handle);
        if(CURLE_OK != ret)
        {
            return_value = ret; 
            goto nomal_exist;
        }
        
        ret = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &header_data->response_code);
        if(CURLE_OK != ret)
        {
            return_value = HTTP_CLIENT_RET_GETINFO_ERROR; 
            goto nomal_exist;
        }
    }
    else
    {
            return_value = HTTP_CLIENT_RET_CURL_ERROR; 
            goto nomal_exist;
    }

nomal_exist:
    curl_slist_free_all(headerlist);
    if(NULL == handle)
    {
        curl_easy_cleanup(curl_handle);
    }

    return return_value;
}




int HttpClientCmGetRequest(CURL                 *handle,
                         unsigned char          *url,
                         unsigned char          *keyname,
                         unsigned char          *signature,
                         unsigned long           timestamp,
                         unsigned char          *nonce,
                         unsigned long           TimeOut,
                         HTTP_RESPONSE_HEADER   *header_data,
                         void                   *response_data, 
                         size_t (*write_callback)(void *, size_t , size_t , void *))
{
    int return_value = 0;
    CURLcode ret;
    CURL *curl_handle = NULL;
    struct curl_slist *headerlist = NULL;
    char headerParam[128] = {0};
    
    if(NULL == url || NULL == header_data)
    {
        return HTTP_CLIENT_RET_PARAMETER_ERROR;
    }

    if(NULL == handle)
    {
        curl_handle = curl_easy_init();
    }
    else
    {
        curl_handle = handle;
        curl_easy_reset(curl_handle);
    }

    headerlist = curl_slist_append(headerlist, HTTP_HEADER_SOURCE);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    sprintf(headerParam,"keyname:%s",keyname);
    headerlist = curl_slist_append(headerlist, headerParam);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    headerlist = curl_slist_append(headerlist, HTTP_HEADER_AUTH_TYPE);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    sprintf(headerParam,"signature:%s",signature);
    headerlist = curl_slist_append(headerlist, headerParam);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }
    
    sprintf(headerParam,"timestamp:%lu",timestamp);
    headerlist = curl_slist_append(headerlist, headerParam);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    sprintf(headerParam,"nonce:%s",nonce);
    headerlist = curl_slist_append(headerlist, headerParam);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    
    if(curl_handle) 
    {
        curl_easy_setopt(curl_handle, CURLOPT_CUSTOMREQUEST, "GET");
        curl_easy_setopt(curl_handle, CURLOPT_URL, url);
        curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
        curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
        /*curl_easy_setopt(curl_handle, CURLOPT_HEADER, 1L);*/
        
        curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);

        if(strncmp((char *)url, "https", strlen("https")) == 0)
        {        
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L); 
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);         
        }        
        
        if(response_data)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);

        if(write_callback)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);            

        ret = curl_easy_perform(curl_handle);
        if(CURLE_OK != ret)
        {
            return_value = ret; 
            goto nomal_exist;
        }
        
        ret = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &(header_data->response_code));
        if(CURLE_OK != ret)
        {
            return_value = ret; 
            goto nomal_exist;
        }
    }
    else
    {
            return_value = HTTP_CLIENT_RET_CURL_ERROR; 
            goto nomal_exist;
    }

nomal_exist:
    curl_slist_free_all(headerlist);
    if(NULL == handle)
    {
        curl_easy_cleanup(curl_handle);
    }

    return return_value;
}
                         
                         
 int HttpClientCmPutRequest(CURL                   *handle,
                             unsigned char          *url,
                             unsigned char          *keyname,
                             unsigned char          *signature,
                             unsigned long           timestamp,
                             unsigned char          *nonce,
                             char                   *postdata,
                             unsigned long          TimeOut,
                             HTTP_RESPONSE_HEADER   *header_data,
                             void                   *response_data,
                             size_t (*write_callback)(void *, size_t , size_t , void *))
 {
     int return_value = HTTP_CLIENT_RET_NO_ERROR;
     CURLcode ret;
     CURL *curl_handle = NULL;
     long len;
     struct curl_slist *headerlist = NULL;
     char headerParam[128] = {0};
     
     if(NULL == url || NULL == header_data)
     {
         return HTTP_CLIENT_RET_PARAMETER_ERROR; 
     }
 
     headerlist = curl_slist_append(headerlist, HTTP_HEADER_SOURCE);
     if(NULL == headerlist)
     {
         return HTTP_CLIENT_RET_HEADER_ERROR; 
     }
 
     sprintf(headerParam,"keyname:%s",keyname);
     headerlist = curl_slist_append(headerlist, headerParam);
     if(NULL == headerlist)
     {
         return HTTP_CLIENT_RET_HEADER_ERROR; 
     }
 
     headerlist = curl_slist_append(headerlist, HTTP_HEADER_AUTH_TYPE);
     if(NULL == headerlist)
     {
         return HTTP_CLIENT_RET_HEADER_ERROR; 
     }
 
     sprintf(headerParam,"signature:%s",signature);
     headerlist = curl_slist_append(headerlist, headerParam);
     if(NULL == headerlist)
     {
         return HTTP_CLIENT_RET_HEADER_ERROR; 
     }
     
     sprintf(headerParam,"timestamp:%lu",timestamp);
     headerlist = curl_slist_append(headerlist, headerParam);
     if(NULL == headerlist)
     {
         return HTTP_CLIENT_RET_HEADER_ERROR; 
     }
 
     sprintf(headerParam,"nonce:%s",nonce);
     headerlist = curl_slist_append(headerlist, headerParam);
     if(NULL == headerlist)
     {
         return HTTP_CLIENT_RET_HEADER_ERROR; 
     }
 
     
     if(NULL == handle)
     {
         curl_handle = curl_easy_init();
     }
     else
     {
         curl_handle = handle;
         curl_easy_reset(curl_handle);
     }    
     
     if(curl_handle) 
     {  
     
         curl_easy_setopt(curl_handle, CURLOPT_CUSTOMREQUEST, "PUT");
         curl_easy_setopt(curl_handle, CURLOPT_URL, url);
         curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
         curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
         curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
         curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);
         curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
         curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);  
 
         if(strncmp((char *)url, "https", strlen("https")) == 0)
         {        
             curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L); 
             curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);         
         }
 
         if(response_data)
             curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);
 
         if(write_callback)
             curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);    
         
         if(postdata)
         {
             len = strlen(postdata);
             curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDSIZE, len);
             curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDS, postdata);
         }
         
         ret = curl_easy_perform(curl_handle);
         if(CURLE_OK != ret)
         {
             return_value = ret; 
             goto nomal_exist;
         }
         
         ret = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &header_data->response_code);
         if(CURLE_OK != ret)
         {
             return_value = HTTP_CLIENT_RET_GETINFO_ERROR; 
             goto nomal_exist;
         }
     }
     else
     {
             return_value = HTTP_CLIENT_RET_CURL_ERROR; 
             goto nomal_exist;
     }
 
 nomal_exist:
     curl_slist_free_all(headerlist);
     if(NULL == handle)
     {
         curl_easy_cleanup(curl_handle);
     }
 
     return return_value;
 }
                             
 
 
 
 
 int HttpClientCmDeleteRequest(CURL                 *handle,
                          unsigned char          *url,
                          unsigned char          *keyname,
                          unsigned char          *signature,
                          unsigned long           timestamp,
                          unsigned char          *nonce,
                          unsigned long           TimeOut,
                          HTTP_RESPONSE_HEADER   *header_data,
                          void                   *response_data,
                          size_t (*write_callback)(void *, size_t , size_t , void *))
 {
     int return_value = 0;
     CURLcode ret;
     CURL *curl_handle = NULL;
     struct curl_slist *headerlist = NULL;
     char headerParam[128] = {0};
     
     if(NULL == url || NULL == header_data)
     {
         return HTTP_CLIENT_RET_PARAMETER_ERROR;
     }
 
     if(NULL == handle)
     {
         curl_handle = curl_easy_init();
     }
     else
     {
         curl_handle = handle;
         curl_easy_reset(curl_handle);
     }
 
     headerlist = curl_slist_append(headerlist, HTTP_HEADER_SOURCE);
     if(NULL == headerlist)
     {
         return HTTP_CLIENT_RET_HEADER_ERROR; 
     }
 
     sprintf(headerParam,"keyname:%s",keyname);
     headerlist = curl_slist_append(headerlist, headerParam);
     if(NULL == headerlist)
     {
         return HTTP_CLIENT_RET_HEADER_ERROR; 
     }
 
     headerlist = curl_slist_append(headerlist, HTTP_HEADER_AUTH_TYPE);
     if(NULL == headerlist)
     {
         return HTTP_CLIENT_RET_HEADER_ERROR; 
     }
 
     sprintf(headerParam,"signature:%s",signature);
     headerlist = curl_slist_append(headerlist, headerParam);
     if(NULL == headerlist)
     {
         return HTTP_CLIENT_RET_HEADER_ERROR; 
     }
     
     sprintf(headerParam,"timestamp:%lu",timestamp);
     headerlist = curl_slist_append(headerlist, headerParam);
     if(NULL == headerlist)
     {
         return HTTP_CLIENT_RET_HEADER_ERROR; 
     }
 
     sprintf(headerParam,"nonce:%s",nonce);
     headerlist = curl_slist_append(headerlist, headerParam);
     if(NULL == headerlist)
     {
         return HTTP_CLIENT_RET_HEADER_ERROR; 
     }
 
     
     if(curl_handle) 
     {
         curl_easy_setopt(curl_handle, CURLOPT_CUSTOMREQUEST, "DELETE");
         curl_easy_setopt(curl_handle, CURLOPT_URL, url);
         curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
         curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
         curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
         curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);
         curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
         curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);
         /*curl_easy_setopt(curl_handle, CURLOPT_HEADER, 1L);*/

         if(strncmp((char *)url, "https", strlen("https")) == 0)
         {        
             curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L); 
             curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);
         }        
         if(response_data)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);
         if(write_callback)
             curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);

         ret = curl_easy_perform(curl_handle);
         if(CURLE_OK != ret)
         {
             return_value = ret; 
             goto nomal_exist;
         }
         ret = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &(header_data->response_code));
         if(CURLE_OK != ret)
         {
             return_value = ret; 
             goto nomal_exist;
         }
     }
     else
     {
             return_value = HTTP_CLIENT_RET_CURL_ERROR; 
             goto nomal_exist;
     }
 
nomal_exist:
    curl_slist_free_all(headerlist);
    if(NULL == handle)
    {
     curl_easy_cleanup(curl_handle);
    }

    return return_value;


 }
                          
int HttpClientCmDeleteWithDataRequest(CURL                 *handle,
                        unsigned char          *url,
                        unsigned char          *keyname,
                        unsigned char          *signature,
                        unsigned long           timestamp,
                        unsigned char          *nonce,
                        char                   *postdata,
                        unsigned long           TimeOut,
                        HTTP_RESPONSE_HEADER   *header_data,
                        void                   *response_data,
                        size_t (*write_callback)(void *, size_t , size_t , void *))
{
   int return_value = 0;
   CURLcode ret;
   long len;
   CURL *curl_handle = NULL;
   struct curl_slist *headerlist = NULL;
   char headerParam[128] = {0};
   
   if(NULL == url || NULL == header_data)
   {
       return HTTP_CLIENT_RET_PARAMETER_ERROR;
   }

   if(NULL == handle)
   {
       curl_handle = curl_easy_init();
   }
   else
   {
       curl_handle = handle;
       curl_easy_reset(curl_handle);
   }

   headerlist = curl_slist_append(headerlist, HTTP_HEADER_SOURCE);
   if(NULL == headerlist)
   {
       return HTTP_CLIENT_RET_HEADER_ERROR; 
   }

   sprintf(headerParam,"keyname:%s",keyname);
   headerlist = curl_slist_append(headerlist, headerParam);
   if(NULL == headerlist)
   {
       return HTTP_CLIENT_RET_HEADER_ERROR; 
   }

   headerlist = curl_slist_append(headerlist, HTTP_HEADER_AUTH_TYPE);
   if(NULL == headerlist)
   {
       return HTTP_CLIENT_RET_HEADER_ERROR; 
   }

   sprintf(headerParam,"signature:%s",signature);
   headerlist = curl_slist_append(headerlist, headerParam);
   if(NULL == headerlist)
   {
       return HTTP_CLIENT_RET_HEADER_ERROR; 
   }
   
   sprintf(headerParam,"timestamp:%lu",timestamp);
   headerlist = curl_slist_append(headerlist, headerParam);
   if(NULL == headerlist)
   {
       return HTTP_CLIENT_RET_HEADER_ERROR; 
   }

   sprintf(headerParam,"nonce:%s",nonce);
   headerlist = curl_slist_append(headerlist, headerParam);
   if(NULL == headerlist)
   {
       return HTTP_CLIENT_RET_HEADER_ERROR; 
   }

   
   if(curl_handle) 
   {
       curl_easy_setopt(curl_handle, CURLOPT_CUSTOMREQUEST, "DELETE");
       curl_easy_setopt(curl_handle, CURLOPT_URL, url);
       curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
       curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
       curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
       curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);
       curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
       curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);
       /*curl_easy_setopt(curl_handle, CURLOPT_HEADER, 1L);*/

       if(strncmp((char *)url, "https", strlen("https")) == 0)
       {        
           curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L); 
           curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);
       }        
       if(response_data)
          curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);
       if(write_callback)
           curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);
       if(postdata)
       {
           len = strlen(postdata);
           curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDSIZE, len);
           curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDS, postdata);
       }
       ret = curl_easy_perform(curl_handle);
       if(CURLE_OK != ret)
       {
           return_value = ret; 
           goto nomal_exist;
       }
       ret = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &(header_data->response_code));
       if(CURLE_OK != ret)
       {
           return_value = ret; 
           goto nomal_exist;
       }
   }
   else
   {
           return_value = HTTP_CLIENT_RET_CURL_ERROR; 
           goto nomal_exist;
   }

nomal_exist:
  curl_slist_free_all(headerlist);
  if(NULL == handle)
  {
   curl_easy_cleanup(curl_handle);
  }

  return return_value;


}
                        
int HttpClientPostCrFileRequest(CURL                    *handle,
                              unsigned char           *url,
                              struct curl_slist *headerlist,
                              HTTP_POST               *jsonfile_post,
                              unsigned long           TimeOut,
                              HTTP_RESPONSE_HEADER    *header_data,
                              void                    *response_data,
                              size_t (*write_callback)(void *, size_t , size_t , void *))
{
    int ret = HTTP_CLIENT_RET_NO_ERROR;
    CURLcode curl_code;
    CURL *curl_handle = NULL;
    
    if(NULL == url || NULL == header_data || NULL == headerlist || NULL == jsonfile_post)
    {
        return HTTP_CLIENT_RET_PARAMETER_ERROR; 
    }
    
    if(NULL == handle)
    {
        curl_handle = curl_easy_init();
    }
    else
    {
        curl_handle = handle;
        curl_easy_reset(curl_handle);
    }    

    if(curl_handle) 
    {
        curl_easy_setopt(curl_handle, CURLOPT_POST, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_URL, url);
        curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
        curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
        curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);  

        if(strncmp((char *)url, "https", strlen("https")) == 0)
        {        
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L); 
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);         
        }

        if(jsonfile_post)
            curl_easy_setopt(curl_handle, CURLOPT_HTTPPOST, jsonfile_post);
        
        if(response_data)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);

        if(write_callback)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);
        
        curl_code = curl_easy_perform(curl_handle);
        if(CURLE_OK != curl_code)
        {
            ret = curl_code; 
            goto nomal_exist;
        }
        curl_code = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &header_data->response_code);
        if(CURLE_OK != curl_code)
        {
            ret = curl_code; 
            goto nomal_exist;
        }            
    }
    else
    {
        ret = HTTP_CLIENT_RET_CURL_ERROR;
        goto nomal_exist;
    }

nomal_exist:
    curl_slist_free_all(headerlist);
    
    if(jsonfile_post)
        curl_formfree(jsonfile_post);
    
    if(NULL == handle)
    {
        curl_easy_cleanup(curl_handle);
    }

    return ret;
} 
                               

int HttpClientPostCmFormFileRequest(CURL                    *handle,
                              unsigned char           *url,
                              unsigned char           *keyname,
                              unsigned char           *signature,
                              unsigned long           timestamp,
                              unsigned char           *nonce,
                               HTTP_POST               *post,
                              unsigned long           TimeOut,
                              HTTP_RESPONSE_HEADER    *header_data,
                              void                    *response_data,
                              size_t (*write_callback)(void *, size_t , size_t , void *))
{
    int ret = HTTP_CLIENT_RET_NO_ERROR;
    CURLcode curl_code;
    CURL *curl_handle = NULL;
    struct curl_slist *headerlist = NULL;
    char headerParam[128] = {0};

    if(NULL == url || NULL == header_data)
    {
        return HTTP_CLIENT_RET_PARAMETER_ERROR; 
    }

    headerlist = curl_slist_append(headerlist, HTTP_HEADER_SOURCE);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    sprintf(headerParam,"keyname:%s",keyname);
    headerlist = curl_slist_append(headerlist, headerParam);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    headerlist = curl_slist_append(headerlist, HTTP_HEADER_AUTH_TYPE);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    headerlist = curl_slist_append(headerlist, HTTP_HEADER_CONTENT_TYPE_FORM_DATA);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    sprintf(headerParam,"signature:%s",signature);
    headerlist = curl_slist_append(headerlist, headerParam);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }
    
    sprintf(headerParam,"timestamp:%lu",timestamp);
    headerlist = curl_slist_append(headerlist, headerParam);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    sprintf(headerParam,"nonce:%s",nonce);
    headerlist = curl_slist_append(headerlist, headerParam);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }
    headerlist = curl_slist_append(headerlist, HTTP_HEADER_EXPECT);
    if(NULL == headerlist)
    {
        return HTTP_CLIENT_RET_HEADER_ERROR; 
    }

    
    if(NULL == handle)
    {
        curl_handle = curl_easy_init();
    }
    else
    {
        curl_handle = handle;
        curl_easy_reset(curl_handle);
    }    

    if(curl_handle) 
    {
        curl_easy_setopt(curl_handle, CURLOPT_POST, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_URL, url);
        curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
        curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
        curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
        curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);  

        if(strncmp((char *)url, "https", strlen("https")) == 0)
        {        
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L); 
            curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);         
        }
        
        if(post)
            curl_easy_setopt(curl_handle, CURLOPT_HTTPPOST, post);

        if(response_data)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);

        if(write_callback)
            curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);
        
        curl_code = curl_easy_perform(curl_handle);
        if(CURLE_OK != curl_code)
        {
            ret = curl_code; 
            goto nomal_exist;
        }
        curl_code = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &header_data->response_code);
        if(CURLE_OK != curl_code)
        {
            ret = curl_code; 
            goto nomal_exist;
        }            
    }
    else
    {
        ret = HTTP_CLIENT_RET_CURL_ERROR;
        goto nomal_exist;
    }

nomal_exist:
    curl_slist_free_all(headerlist);
    
    if(post)
        curl_formfree(post);
    
    if(NULL == handle)
    {
        curl_easy_cleanup(curl_handle);
    }

    return ret;
} 
                              
 int HttpClientPostRequestWithSelfDefinedHeader( CURL                   *handle,
                                                 unsigned char          *url,
                                                 char                   *content_type,
                                                 char                   *header_list,
                                                 char                   *postdata,
                                                 unsigned long          TimeOut,
                                                 HTTP_RESPONSE_HEADER   *header_data,
                                                 void                   *response_data,
                                                 size_t (*write_callback)(void *, size_t , size_t , void *))
 {
     int return_value = HTTP_CLIENT_RET_NO_ERROR;
     CURLcode ret;
     CURL *curl_handle = NULL;
     long len = 0;
     struct curl_slist *headerlist = NULL;
 
     (void)content_type;
     if(NULL == url || NULL == header_list || NULL == header_data)
     {
         return HTTP_CLIENT_RET_PARAMETER_ERROR; 
     }
 
     if(NULL == handle)
     {
         curl_handle = curl_easy_init();
     }
     else
     {
         curl_handle = handle;
         curl_easy_reset(curl_handle);
     }
 
     headerlist = (struct curl_slist *)header_list;
 
     if(curl_handle)
     {
         curl_easy_setopt(curl_handle, CURLOPT_POST, 1L);
         curl_easy_setopt(curl_handle, CURLOPT_URL, url);
         curl_easy_setopt(curl_handle, CURLOPT_NOSIGNAL, 1L);
         curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TimeOut);
         curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, HTTP_CONNECTION_TIMEOUT);
         curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headerlist);
         curl_easy_setopt(curl_handle, CURLOPT_HEADERFUNCTION, HttpHeaderFunction);
         curl_easy_setopt(curl_handle, CURLOPT_HEADERDATA, header_data);
 
         if(strncmp((char *)url, "https", strlen("https")) == 0)
         {
             curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L);
             curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);
         }
 
         if(response_data)
             curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, response_data);
 
         if(write_callback)
             curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);
 
         if (postdata)
             len = strlen(postdata);
         curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDSIZE, len);
         curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDS, postdata);
 
         ret = curl_easy_perform(curl_handle);
         if(CURLE_OK != ret)
         {
             return_value = ret; 
             goto nomal_exist;
         }
 
         ret = curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &header_data->response_code);
         if(CURLE_OK != ret)
         {
             return_value = HTTP_CLIENT_RET_GETINFO_ERROR; 
             goto nomal_exist;
         }
     }
     else
     {
         return_value = HTTP_CLIENT_RET_CURL_ERROR; 
         goto nomal_exist;
     }
 
 nomal_exist:
     /*curl_slist_free_all(headerlist);*/
     if(NULL == handle)
     {
         curl_easy_cleanup(curl_handle);
     }
 
     return return_value;
 }


struct curl_slist *apdHeaderlistGeneration(char *auth, unsigned long ccgeid, unsigned long version, int isTransfered)
{
    struct curl_slist *header_list = NULL;
    char authorization[128] = {0};
    char calllogid[64] = {0};
    char Version[8] = {0};
    char IsTransfered[8] = {0};

    snprintf(authorization, sizeof(authorization), "Authorization: %s", auth);
    snprintf(calllogid, sizeof(calllogid), "ccgeid: %lu", ccgeid);
    header_list = curl_slist_append(header_list, "Accept: application/json");
    header_list = curl_slist_append(header_list, "Content-type: application/json");
    header_list = curl_slist_append(header_list, authorization);
    
    snprintf(Version, sizeof(Version), "Version: %lu", version);
    header_list = curl_slist_append(header_list, Version);
    
    if(isTransfered)
    {
        snprintf(IsTransfered, sizeof(IsTransfered), "isTransfered: %d", isTransfered);
        header_list = curl_slist_append(header_list, IsTransfered);
    }
    
    header_list = curl_slist_append(header_list, calllogid);

    return header_list;
}


