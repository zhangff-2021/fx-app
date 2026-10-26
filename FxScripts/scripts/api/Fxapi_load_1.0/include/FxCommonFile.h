#ifndef __EMIC_FILE_H__
#define __EMIC_FILE_H__

/**
 *  \function EmicCreateDir
 *  \author 
 *  \date
 *  \param [in] path 待创建的目录路径 可以相对路径和绝对路径
 *  \return 0 创建成功 1创建失败
 *  \details 创建一个目录(单级、多级)
 */
int EmicCreateDir(const char* path)
{
    int beginCmpPath;
    int endCmpPath;
    int fullPathLen;
    int pathLen = strlen(path);
    char currentPath[128] = {0};
    char fullPath[128] = {0};
    int i =0;
    char *ptr = NULL;
    printf("path = %s\n", path);
    //相对路径
    if('/' != path[0])
    {
        //获取当前路径
        ptr = getcwd(currentPath, sizeof(currentPath));
        strcat(currentPath, "/");
        printf("currentPath = %s\n", currentPath);
        beginCmpPath = strlen(currentPath);
        strcat(currentPath, path);
        if(path[pathLen] != '/')
        {
            strcat(currentPath, "/");
        }
        endCmpPath = strlen(currentPath);

    }
    else
    {
        //绝对路径
        int pathLen = strlen(path);
        strcpy(currentPath, path);
        if(path[pathLen] != '/')
        {
            strcat(currentPath, "/");
        }
        beginCmpPath = 1;
        endCmpPath = strlen(currentPath);
    }
    //创建各级目录
    for(i = beginCmpPath; i < endCmpPath ; i++ )
    {
        if('/' == currentPath[i])
        {
            currentPath[i] = '\0';
            if(access(currentPath, F_OK) != 0)
            {
                if(mkdir(currentPath, 0755) == -1)
                {
                    printf("currentPath = %s\n", currentPath);
                    perror("mkdir error %s\n");
                    return -1;
                }
            }
            currentPath[i] = '/';
        }
    }
    return 0;
}


//绝对路径—+文件名 比如 /usr/local/temp.txt
int EmicDeleteFile1(const char* fileName)
{
    if(NULL == fileName)
    {
        return -1;
    }

    return remove(fileName);
}

//成功返回0;失败返回其它值
int EmicDeleteFile(const char* fileDir, const char* fileName)
{
    char currentPath[128] = {0};
    int lenPath = 0;
    if(NULL == fileName)
    {
        return -1;
    }

    if(NULL == fileDir)
    {
        return EmicDeleteFile1(fileName);
    }

    char temp[256]={0};
    strcpy(currentPath, fileDir);

    if(currentPath[strlen(fileDir)] != '/')
    {
        strcat(currentPath, "/");
    }
    snprintf(temp, 256, "%s%s", currentPath,fileName);
    return EmicDeleteFile1(temp);
}



#endif
