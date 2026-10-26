#ifndef __EMICNET_HTTP_CLIENT_API_H__
#define __EMICNET_HTTP_CLIENT_API_H__

#include <curl/curl.h>

#define HTTP_HEADER_KEEP_ALIVE              "Connection: Keep-Alive"
#define HTTP_HEADER_EXPECT                  "Expect: 100-continue"
#define HTTP_HEADER_CONTENT_TYPE_XML        "Content-Type: application/xml;charset=utf-8"
#define HTTP_HEADER_CONTENT_TYPE_FORM       "Content-Type: application/x-www-form-urlencoded"
#define HTTP_HEADER_CONTENT_TYPE_FORM_DATA       "Content-Type: multipart/form-data"
#define HTTP_HEADER_ACCEPT_XML              "Accept: application/xml"
#define HTTP_HEADER_ACCEPT_JSON             "Accept: application/json"
#define HTTP_CONTENT_TYPE_AUDIO_WAV         "audio/x-wav"
#define HTTP_HEADER_CONTENT_LENGTH          "Content-Length: "
#define HTTP_HEADER_AUTHORIZATION           "Authorization:"

#define HTTP_HEADER_CONTENT_TYPE_JSON       "Content-Type: application/json;charset=utf-8"
#define HTTP_HEADER_ACCEPT_CSV              "Accept: application/csv"

#define HTTP_HEADER_SOURCE                  "source:server.api"
#define HTTP_HEADER_AUTH_TYPE               "auth-type:signature"
#define HTTP_HEADER_FILE_NAME               "api.wav"

#define HTTP_CONNECTION_TIMEOUT             5L
#define HTTP_HEADER_BUFFER_LENGTH           1024     
#define HTTP_HEADER_LINE_MAX_LENGTH         64
#define HTTP_SECTION_NAME_MAX_LENGTH        64
#define HTTP_SECTION_CONTENT_MAX_LENGTH     64
#define HTTP_FILE_PATH_MAX_LEN              256



#define HTTP_CLIENT_RET_NO_ERROR        0
#define HTTP_CLIENT_RET_PARAMETER_ERROR (HTTP_CLIENT_RET_NO_ERROR - 1)
#define HTTP_CLIENT_RET_CURL_ERROR      (HTTP_CLIENT_RET_NO_ERROR - 2)
#define HTTP_CLIENT_RET_OPEN_FILE_ERROR (HTTP_CLIENT_RET_NO_ERROR - 3)
#define HTTP_CLIENT_RET_HEADER_ERROR    (HTTP_CLIENT_RET_NO_ERROR - 4)
#define HTTP_CLIENT_RET_PERFORM_ERROR   (HTTP_CLIENT_RET_NO_ERROR - 5)
#define HTTP_CLIENT_RET_GETINFO_ERROR   (HTTP_CLIENT_RET_NO_ERROR - 6)

#define  UNUSED_ARG(arg)  (void)arg


typedef struct curl_httppost HTTP_POST;

typedef struct
{
    char*   content;
    size_t     size;    /* size of content */
    size_t     buf_size; /* full buffer size */
}HTTP_RESPONSE;


typedef struct
{
    long response_code;
    long content_len;
    char content_type[HTTP_HEADER_LINE_MAX_LENGTH];
}HTTP_RESPONSE_HEADER;

typedef struct
{
    char name[HTTP_SECTION_NAME_MAX_LENGTH];
    char content[HTTP_SECTION_CONTENT_MAX_LENGTH];
}HTTP_POST_SECTION;

/*should call in main thread*/
int HttpClientSetUpEnvironment();

void HttpClientCleanUpEnvironment();


CURL *HttpClientInitHandle();

void HttpClientCleanUpHandle(CURL *curl_handle);

HTTP_POST* MakeHttpPost(HTTP_POST_SECTION *sections, int count, const char *file, const char *buffer);
HTTP_POST *MakeFilePost(HTTP_POST_SECTION *sections, int count, const char *filePath);
HTTP_POST *MakeCsvFilePost(HTTP_POST_SECTION *sections, int count, const char *filePath);


/*userdata: HTTP_RESPONSE*/
size_t OnHttpResponseData(void *ptr, size_t size, size_t nmemb, void *userdata);

int HttpClientGetRequest(CURL                   *handle,
                         unsigned char          *url,
                         unsigned long          TimeOut,
                         HTTP_RESPONSE_HEADER   *header_data,
                         void                   *response_data, 
                         size_t (*write_callback)(void *, size_t , size_t , void *));



int HttpClientPostRequest(CURL                   *handle,
                          unsigned char          *url,
                          char                   *content_type,
                          char                   *postdata,
                          unsigned long          TimeOut,
                          HTTP_RESPONSE_HEADER   *header_data,  
                          void                   *response_data,
                          size_t (*write_callback)(void *, size_t , size_t , void *));

int HttpSpiPostRequest(CURL *handel,
                unsigned char *url,
                char *clientId,
                char *clientSecret,
                char *postdata,
                unsigned long TimeOut,
                HTTP_RESPONSE_HEADER   *header_data,
                void                   *response_data,
                size_t (*write_callback)(void *, size_t , size_t , void *));

int HttpClientPostRequestWithAuthorization(CURL                   *handle,
                                          unsigned char          *url,
                                          char                   *content_type,
                                          char                   *authorization,
                                          char                   *postdata,
                                          unsigned long          TimeOut,
                                          HTTP_RESPONSE_HEADER   *header_data,  
                                          void                   *response_data,
                                          size_t (*write_callback)(void *, size_t , size_t , void *));

int HttpClientPostFileRequest(CURL                    *handle,
                              unsigned char           *url,
                              unsigned long           TimeOut,
                              HTTP_POST               *post,
                              HTTP_RESPONSE_HEADER    *header_data,
                              void                    *response_data,
                              size_t (*write_callback)(void *, size_t , size_t , void *));


int HttpClientDeleteRequest(CURL           *handle,
                            unsigned char  *url,
                            unsigned long  TimeOut,
                            long           *response_code, 
                            HTTP_RESPONSE    *response_headers);

int HttpClientUploadFile(CURL           *handle,
                         unsigned char  *url,
                         unsigned long  TimeOut,
                         const char  *filepath,
                         long           *response_code, 
                         HTTP_RESPONSE    *response_headers);

int HttpClientDownloadFile(CURL           *handle,
                           unsigned char  *url,
                           unsigned long  TimeOut,
                           const char  *filepath,
                           HTTP_RESPONSE_HEADER   *header_data);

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
                            size_t (*write_callback)(void *, size_t , size_t , void *));

int HttpClientCmGetRequest(CURL                 *handle,
                         unsigned char          *url,
                         unsigned char          *keyname,
                         unsigned char          *signature,
                         unsigned long           timestamp,
                         unsigned char          *nonce,
                         unsigned long           TimeOut,
                         HTTP_RESPONSE_HEADER   *header_data,
                         void                   *response_data, 
                         size_t (*write_callback)(void *, size_t , size_t , void *));

int HttpClientCmDeleteRequest(CURL                 *handle,
                         unsigned char          *url,
                         unsigned char          *keyname,
                         unsigned char          *signature,
                         unsigned long           timestamp,
                         unsigned char          *nonce,
                         unsigned long           TimeOut,
                         HTTP_RESPONSE_HEADER   *header_data,
                         void                   *response_data,
                         size_t (*write_callback)(void *, size_t , size_t , void *));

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
                        size_t (*write_callback)(void *, size_t , size_t , void *));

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
                            size_t (*write_callback)(void *, size_t , size_t , void *));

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
                              size_t (*write_callback)(void *, size_t , size_t , void *));


int HttpClientPostCrFileRequest(CURL                    *handle,
                            unsigned char           *url,
                            struct curl_slist *headerlist,
                            HTTP_POST               *jsonfile_post,
                            unsigned long           TimeOut,
                            HTTP_RESPONSE_HEADER    *header_data,
                            void                    *response_data,
                            size_t (*write_callback)(void *, size_t , size_t , void *));




HTTP_POST* MakeCrHttpPost(HTTP_POST_SECTION *sections, int count, const char *filename, const char *buffer);
HTTP_POST* MakeCmFileHttpPost(HTTP_POST_SECTION *sections, int count, const char *filename, const char *buffer, size_t size, const char *file_type);
int HttpClientPostRequestWithSelfDefinedHeader( CURL                   *handle,
                                                unsigned char          *url,
                                                char                   *content_type,
                                                char                   *header_list,
                                                char                   *postdata,
                                                unsigned long          TimeOut,
                                                HTTP_RESPONSE_HEADER   *header_data,
                                                void                   *response_data,
                                                size_t (*write_callback)(void *, size_t , size_t , void *));

struct curl_slist *apdHeaderlistGeneration(char *auth, unsigned long ccgeid, unsigned long version, int isTransfered);

#endif
