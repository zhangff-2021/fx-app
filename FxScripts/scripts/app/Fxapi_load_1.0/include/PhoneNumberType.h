/*
 *  Header file of checking phone number type: PhoneNumberType.h
 */

#ifndef __PHONE_NUMBER_TYPE_H__
#define __PHONE_NUMBER_TYPE_H__

#include <string.h>

#define MINIMUM_LENGTH_OF_SPECIAL_NUMBER    3
#define MINIMUM_LENGTH_OF_SERVICE_NUMBER    5

/* 固话号码裸号长度 */
#define MINIMUM_LENGTH_OF_FIXED_NUMBER  7
#define MAXIMUM_LENGTH_OF_FIXED_NUMBER  8
#define LENGTH_OF_BEIJING_FIXED_NUMBER  MAXIMUM_LENGTH_OF_FIXED_NUMBER

#define MINIMUM_LENGTH_OF_MOBILE_NUMBER 11

#define MAXIMUM_LENGTH_OF_PHONE_NUMBER  20

enum
{
    PHONE_NUMBER_INVALID_ARGUMENT = -1, /* 输入参数错误 */
    
    PHONE_NUMBER_TYPE_MOBILE = 0,       /* 包括物联网卡号码 */
    PHONE_NUMBER_TYPE_FIXED,            /* 固话号码 */
    PHONE_NUMBER_TYPE_INTERNATIONAL,    /* 00xxxxx */
    PHONE_NUMBER_TYPE_SPECIAL,          /* 11x,12x */
    PHONE_NUMBER_TYPE_SERVICE,          /* 9xxxx,400xxxxxxx,800xxxxxxx,100xx */
    PHONE_NUMBER_TYPE_MAYBE_LOCAL_FIXED,/* 可能是不带区号的本地固话号码 */

    /* 非法号码 */
    PHONE_NUMBER_INVALID_NUMBER = 100,  /* 号码完全无效，通话终止 */

    /* 以下号码可能错误，不影响呼入，但可终止呼出通话 */
    PHONE_NUMBER_MAYBE_ILLEGAL,         /* 号码可能非法 */
    PHONE_NUMBER_LENGTH_TOO_SHORT,      /* 号码过短 */
    PHONE_NUMBER_LENGTH_TOO_LONG,       /* 号码过长 */
};

static inline int isValidPhoneNumber(char *number)
{
    unsigned char *p = (unsigned char *)number;
    int n = 0;
    
    if(NULL == number)
        return 0;

    /* 首字符必须是数字 */
    if(p[0] < '0' || p[0] > '9')
        return 0;

    p++;
    n++;
    while(*p != '\0')
    {
        if(*p <= 0x20)
        {
            /* 截止到空格或其它控制字符 */
            *p = '\0';
            p++;
            while(*p != '\0')
            {
                /* 空格后仍有其它可打印字符，则号码也是非法的 */
                if(*p > 0x20)
                    return 0;
                p++;
            }
            break;
        }
        if(*p < '0' || *p > '9')
            return 0;
        p++;
        n++;
    }
    return n;
}

static inline int isServiceNumber(char *number, int len)
{
    char *p = number;
    if(NULL == number)
        return 0;

    /* 100,200,300,400,500,600,700,800均是特殊号码 */
    if(p[0] > '0' && p[0] < '9' && p[1] == '0' && p[2] == '0')
        return 1;

    if(p[0] == '9' && len < MINIMUM_LENGTH_OF_FIXED_NUMBER)
        return 1;

    return 0;
}

static inline void CreateIllegalNumber(int F_0086, int F_zero,
                                       char *district, char *number,
                                       char *truncated_number)
{
    truncated_number[0] = '\0';
    if(F_0086)
    {
        strcat(truncated_number, "0086");
    }
    else if(F_zero)
    {
        strcpy(truncated_number, "0");
    }

    if(district)
    {
        strcat(truncated_number, district);
    }
    strcat(truncated_number, number);
}

/*
 *  电话号码分类，并进行规范化:
 *  输入参数:
 *      src_number - 输入电话号码;
 *  输出参数:
 *      truncated_number - 规范化后的号码;
 *  返回值:
 *      号码类型值:
 *      < 0 - 参数为空;
 *      100 - 号码非法;
 *      > 100 - 不能识别号码.
 */
static inline int PhoneNumberType(char *src_number, char *truncated_number)
{
    char *p = src_number;
    int F_0086 = 0;
    int F_zero = 0;
    int maybe_fixed_number = 0;
    int len;
    int off = 0;
    
    if(NULL == src_number || NULL == truncated_number)
        return PHONE_NUMBER_INVALID_ARGUMENT;

    /* 跳过前面的空格 */
    while(*p <= 0x20)
    {
        if(*p == '\0')
            return PHONE_NUMBER_INVALID_NUMBER;
        p++;
    }

    truncated_number[0] = '\0';
    len = strlen(p);
    
    /* 带国际区号 */
    if(*p == '+' || 0 == strncmp(p, "00", 2))
    {
        /* 跳过国际区号前缀 */
        if(*p == '+')
        {
            p++;
            off++;
        }
        else
        {
            p += 2;
            off += 2;
        }
        
        if(0 == strncmp(p, "86", 2))
        {
            /* 跳过中国国际区号前缀，并标注 */
            p += 2;
            off += 2;
            /* 区号后加'-'，则跳过 */
            if(*p == '-')
            {
                p++;
                off++;
            }
            F_0086 = 1;
        }
        else
        {
            /* 出现非数字，是不合法号码 */
            len = isValidPhoneNumber(p);
            if(len == 0)
                return PHONE_NUMBER_INVALID_NUMBER;
            if(len > MAXIMUM_LENGTH_OF_PHONE_NUMBER)
                return PHONE_NUMBER_LENGTH_TOO_LONG;
            
            if(p[0] == '0')
            {
                /* 第一位为0，保留000，并报错 */
                strcpy(truncated_number, "00");
                strcat(truncated_number, p);
                return PHONE_NUMBER_MAYBE_ILLEGAL;
            }

            /* 国际长途号码，不再判断后面的区号 */
            strcpy(truncated_number, "00");
            strcat(truncated_number, p);
            return PHONE_NUMBER_TYPE_INTERNATIONAL;
        }
    }

    if(F_0086)
    {
        /* 中国区号开头，如果紧跟的是0，则号码非法 */
        if(p[0] == '0')
        {
            len = isValidPhoneNumber(p);
            if(len > 0)
            {
                /* 保留0086，并报错 */
                CreateIllegalNumber(F_0086, F_zero, NULL, p, truncated_number);
                if(len > MAXIMUM_LENGTH_OF_PHONE_NUMBER)
                    return PHONE_NUMBER_LENGTH_TOO_LONG;
                else
                    return PHONE_NUMBER_MAYBE_ILLEGAL;
            }
            else
            {
                return PHONE_NUMBER_INVALID_NUMBER;
            }
        }

        /* 0086后紧跟服务号码，视为全国性的号码，不加区号，包括100xx，200xx，9xxxx */
        if(isServiceNumber(p, len-off))
        {
            len = isValidPhoneNumber(p);
            if(len >= MINIMUM_LENGTH_OF_SERVICE_NUMBER)
            {
                if(len > MAXIMUM_LENGTH_OF_PHONE_NUMBER)
                {
                    CreateIllegalNumber(F_0086, F_zero, NULL, p, truncated_number);
                    return PHONE_NUMBER_LENGTH_TOO_LONG;
                }
                else
                {
                    strcpy(truncated_number, p);
                    return PHONE_NUMBER_TYPE_SERVICE;
                }
            }
            else if(len > 0)
            {
                CreateIllegalNumber(F_0086, F_zero, NULL, p, truncated_number);
                return PHONE_NUMBER_LENGTH_TOO_SHORT;
            }
            else
            {
                return PHONE_NUMBER_INVALID_NUMBER;
            }
        }

        if(p[0] == '1')
        {
            if(p[1] == '0')
            {
                /*
                 *  10开头的号码，可能是北京固话号码(包括0086-10-1xx)，
                 *  也可能是物联网卡号码(0086-10xxxxxxxxx)
                 *  并已经排除100xx
                 */
                maybe_fixed_number = 1;
            }
            else
            {
                /* 0086-11x, 0086-12x, 或0086-13xxxx~0086-19xxxx */
            }
        }
        else if(p[0] >= '2' && p[0] <= '9')
        {
            /*
             *  2-9开头，也不是服务号码，则认为是固话号码: 
             *  0086-2xxxxxxxxxxxx ~ 0086-9xxxxxxxxxxx */
            maybe_fixed_number = 1;
        }
        else
        {
            /* 非数字开头 */
            return PHONE_NUMBER_INVALID_NUMBER;
        }
    }
    else if(p[0] == '0')
    {
        p++;
        off++;
        len--;
        F_zero = 1;
        if(p[0] == '1')
        {
            if(p[1] == '0')
            {
                if(p[2] == '0')
                {
                    /*
                     *  0100xx，视为非法
                     */
                    len = isValidPhoneNumber(p);
                    if(len > 0)
                    {
                        CreateIllegalNumber(F_0086, F_zero, NULL, p, truncated_number);
                        if(len > MAXIMUM_LENGTH_OF_PHONE_NUMBER)
                            return PHONE_NUMBER_LENGTH_TOO_LONG;
                        else
                            return PHONE_NUMBER_MAYBE_ILLEGAL;
                    }
                    else
                    {
                        return PHONE_NUMBER_INVALID_NUMBER;
                    }
                }
                /*
                 *  10开头的号码，可能是北京固话号码(包括010-1xx)，
                 *  也可能是物联网卡号码(0-10xxxxxxxxx)
                 */
                maybe_fixed_number = 1;
            }
            else if(p[1] == '1' || p[1] == '2')
            {
                /* 011x,012x,视为非法号码 */
                len = isValidPhoneNumber(p);
                if(len > 0)
                {
                    CreateIllegalNumber(F_0086, F_zero, NULL, p, truncated_number);
                    if(len > MAXIMUM_LENGTH_OF_PHONE_NUMBER)
                        return PHONE_NUMBER_LENGTH_TOO_LONG;
                    else
                        return PHONE_NUMBER_MAYBE_ILLEGAL;
                }
                else
                {
                    return PHONE_NUMBER_INVALID_NUMBER;
                }
            }
            else
            {
                /* 或13xxxx~19xxxx */
            }
        }
        else if(p[0] >= '2' && p[0] <= '9')
        {
            /* 0后面跟2-9，则认为是固话号码 */
            maybe_fixed_number = 1;
        }
        else
        {
            /* 0后非数字 */
            return PHONE_NUMBER_INVALID_NUMBER;
        }
    }
    else if(isServiceNumber(p, len-off))
    {
        len = isValidPhoneNumber(p);
        if(len >= MINIMUM_LENGTH_OF_SERVICE_NUMBER)
        {
            if(len > MAXIMUM_LENGTH_OF_PHONE_NUMBER)
            {
                CreateIllegalNumber(F_0086, F_zero, NULL, p, truncated_number);
                return PHONE_NUMBER_LENGTH_TOO_LONG;
            }
            else
            {
                strcpy(truncated_number, p);
                return PHONE_NUMBER_TYPE_SERVICE;
            }
        }
        else if(len > 0)
        {
            CreateIllegalNumber(F_0086, F_zero, NULL, p, truncated_number);
            return PHONE_NUMBER_LENGTH_TOO_SHORT;
        }
        else
        {
            return PHONE_NUMBER_INVALID_NUMBER;
        }
    }
    else if(p[0] >= '2' && p[0] <= '9')
    {
        /* 首位是2-9 */
        len = isValidPhoneNumber(p);
        if(len > 0)
        {
            if(len > MAXIMUM_LENGTH_OF_PHONE_NUMBER)
            {
                CreateIllegalNumber(F_0086, F_zero, NULL, p, truncated_number);
                return PHONE_NUMBER_LENGTH_TOO_LONG;
            }
            else
            {
                strcpy(truncated_number, p);
                if( len >= MINIMUM_LENGTH_OF_FIXED_NUMBER &&
                    len <= MAXIMUM_LENGTH_OF_FIXED_NUMBER )
                {
                    return PHONE_NUMBER_TYPE_MAYBE_LOCAL_FIXED;
                }
                else if(p[0] == '9' && p[1] == '5')
                {
                    return PHONE_NUMBER_TYPE_SERVICE;
                }                    
                else
                {
                    return PHONE_NUMBER_MAYBE_ILLEGAL;
                }
            }
        }
        else
        {
            return PHONE_NUMBER_INVALID_NUMBER;
        }
    }
    else if(p[0] != '1')
    {
        /* 非数字开头 */
        return PHONE_NUMBER_INVALID_NUMBER;
    }

    if(maybe_fixed_number)
    {
        char district[8] = {0};
        
        /* 2种情况: 1) 10开头; 2) 可能是固话号码 */
        if(len < MINIMUM_LENGTH_OF_SERVICE_NUMBER)
        {
            len = isValidPhoneNumber(p);
            if(len > 0)
            {
                /* 保留0086或0，并报错 */
                CreateIllegalNumber(F_0086, F_zero, NULL, p, truncated_number);
                return PHONE_NUMBER_LENGTH_TOO_SHORT;
            }
            else
            {
                return PHONE_NUMBER_INVALID_NUMBER;
            }
        }
        
        if(p[0] == '1')
        {
            int bj_number = 0;

            /* 一定是10开头的，且100xxx已经在前面处理过，本分支再不会出现 */
            strcpy(district, "10");
            p += 2;
            if(p[0] == '-')
            {
                /* 跳过'-'，且标注一定是北京号码 */
                p++;
                bj_number = 1;
            }

            /* 判断是否纯数字 */
            len = isValidPhoneNumber(p);
            if(len <= 0)
            {
                return PHONE_NUMBER_INVALID_NUMBER;
            }
            else if(bj_number)
            {
                if(p[0] == '0')
                {
                    /* '-'后面不能是'0' */
                    CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                    return PHONE_NUMBER_MAYBE_ILLEGAL;
                }
            }

            if(isServiceNumber(p, len))
            {
                /* 10后面是服务号码，则是北京的服务号码 */
                if(len < MINIMUM_LENGTH_OF_SERVICE_NUMBER)
                {
                    /* 后面的长度小于5 */
                    CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                    return PHONE_NUMBER_LENGTH_TOO_SHORT;
                }
                
                strcpy(truncated_number, "010");
                strcat(truncated_number, p);
                return PHONE_NUMBER_TYPE_SERVICE;
            }
            
            if(len < LENGTH_OF_BEIJING_FIXED_NUMBER)
            {
                /* "10"或'-'后面的长度小于8 */
                if(len < MINIMUM_LENGTH_OF_SPECIAL_NUMBER)
                {
                    /* "10"或'-'后面的长度不能小于3 */
                    CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                    return PHONE_NUMBER_LENGTH_TOO_SHORT;
                }
                
                if(p[0] == '1' && (p[1] == '1' || p[1] == '2'))
                {
                    /* 10-11x, 10-12x，北京的特服号码 */
                    strcpy(truncated_number, "010");
                    strcat(truncated_number, p);
                    return PHONE_NUMBER_TYPE_SPECIAL;
                }
                
                if(bj_number)
                {
                    /* "10-'后面的号码少于8位，如果不是服务号码，则非法 */
                    CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                    return PHONE_NUMBER_MAYBE_ILLEGAL;
                }
                else if(F_zero)
                {
                    /* 首位为0(010xxx)，则不可能是是公共服务号码 */
                    CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                    return PHONE_NUMBER_MAYBE_ILLEGAL;
                }
                else
                {
                    /* 可能是全国性的特殊公共服务号码，101xx - 109xx */
                    strcpy(truncated_number, "10");
                    strcat(truncated_number, p);
                    return PHONE_NUMBER_TYPE_SERVICE;
                }
            }
            else if(len == LENGTH_OF_BEIJING_FIXED_NUMBER)
            {
                /* 8位号码 */
                if(p[0] != '1')
                {
                    /* 北京固话号码 */
                    /* 102xxxxxxx - 109xxxxxxx */
                    strcpy(truncated_number, "010");
                    strcat(truncated_number, p);
                    return PHONE_NUMBER_TYPE_FIXED;
                }
                else
                {
                    /* 101xxxxxxx，北京号码不可能是1开头的8位号码 */
                    CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                    return PHONE_NUMBER_MAYBE_ILLEGAL;
                }
            }
            else
            {
                /* >8位号码 */
                if(!bj_number)
                {
                    /* "10"或"010"后直接跟9位以上号码，可能是物联网卡号 */
                    strcpy(truncated_number, "10");
                    strcat(truncated_number, p);
                    return PHONE_NUMBER_TYPE_MOBILE;
                }
                
                /* "10-"或"010-" */
                if(p[0] == '1' && len >= MINIMUM_LENGTH_OF_MOBILE_NUMBER)
                {
                    /* 大于等于11位，可能是手机或物联网卡号 */
                    strcpy(truncated_number, p);
                    return PHONE_NUMBER_TYPE_MOBILE;
                }
                else
                {
                    CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                    return PHONE_NUMBER_LENGTH_TOO_LONG;
                }
            }
        }
        else
        {
            int n = 0;
            
            /* 02xxxxxxx~09xxxxxxxx, 初步认定是固话号码 */
            /* 跳过区号 */
            if(p[0] == '2')
            {
                /* 02xxxxxxx */
                if(p[1] < '0' || p[1] > '9')
                {
                    return PHONE_NUMBER_INVALID_NUMBER;
                }
                strncpy(district, p, 2);
                district[2] = '\0';
                p += 2;
                n = 2;
            }
            else
            {
                /* 03xxxxxxx~09xxxxxxx */
                if(p[1] < '0' || p[1] > '9' || p[2] < '0' || p[2] > '9')
                {
                    return PHONE_NUMBER_INVALID_NUMBER;
                }
                strncpy(district, p, 3);
                district[3] = '\0';
                p += 3;
                n = 3;
            }
            
            if(p[0] == '-')
            {
                p++;
            }

            len = isValidPhoneNumber(p);
            if(len <= 0)
            {
                return PHONE_NUMBER_INVALID_NUMBER;
            }

            if(p[0] == '0')
            {
                CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                return PHONE_NUMBER_MAYBE_ILLEGAL;
            }
            
            if(len < MINIMUM_LENGTH_OF_SPECIAL_NUMBER)
            {
                CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                return PHONE_NUMBER_LENGTH_TOO_SHORT;
            }

            strcpy(truncated_number, "0");
            strcat(truncated_number, district);
            if(p[0] == '1')
            {
                if(p[1] == '1' || p[1] == '2')
                {
                    /* 某地区11x,12x类特服号码 */
                    strcat(truncated_number, p);
                    return PHONE_NUMBER_TYPE_SPECIAL;
                }
                if(len < MINIMUM_LENGTH_OF_SERVICE_NUMBER)
                {
                    CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                    return PHONE_NUMBER_LENGTH_TOO_SHORT;
                }
                if(p[1] == '0' && len < MINIMUM_LENGTH_OF_MOBILE_NUMBER)
                {
                    /* 某地区公共服务号码, 如10086 */
                    strcat(truncated_number, p);
                    return PHONE_NUMBER_TYPE_SERVICE;
                }
                else
                {
                    /* 13xxxxxx ~ 19xxxxxxx */
                    if(len < MINIMUM_LENGTH_OF_MOBILE_NUMBER)
                    {
                        /* 长度不够，号码非法 */
                        CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                        return PHONE_NUMBER_LENGTH_TOO_SHORT;
                    }
                    else if(len > MINIMUM_LENGTH_OF_MOBILE_NUMBER)
                    {
                        CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                        return PHONE_NUMBER_LENGTH_TOO_LONG;
                    }
                    else
                    {
                        /* 去掉区号，只留手机号，长度只能是11位 */
                        strcpy(truncated_number, p);
                        return PHONE_NUMBER_TYPE_MOBILE;
                    }
                }
            }
            else if(len < MINIMUM_LENGTH_OF_SERVICE_NUMBER)
            {
                CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                return PHONE_NUMBER_LENGTH_TOO_SHORT;
            }
            else if(isServiceNumber(p, len))
            {
                /* 某地区公共服务号码, 如400xxx,9xxxx,等等 */
                strcat(truncated_number, p);
                return PHONE_NUMBER_TYPE_SERVICE;
            }

            if(len > MAXIMUM_LENGTH_OF_FIXED_NUMBER)
            {
                if(0 == strncmp(p, "861", 3))
                {
                    /* 类似025861xxxxxxxxx，实际可能是手机号码 */
                    if((len-2) < MINIMUM_LENGTH_OF_MOBILE_NUMBER)
                    {
                        /* 去掉86后，长度达不到手机号码长度，但总长度又大于固话长度 */
                        CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                        return PHONE_NUMBER_LENGTH_TOO_LONG;
                    }
                    else
                    {
                        /* 去掉前缀，只留手机号 */
                        p += 2;
                        len -= 2;
                        if(len > MAXIMUM_LENGTH_OF_PHONE_NUMBER || p[1] == '1' || p[1] == '2')
                        {
                            /* 去掉86后，号码以11,12开头，号码过长 */
                            CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                            return PHONE_NUMBER_LENGTH_TOO_LONG;
                        }
                        if(p[1] >= '3' && p[1] <= '9' && len > MINIMUM_LENGTH_OF_MOBILE_NUMBER)
                        {
                            /* 去掉86后，号码以13-19开头，号码只能是11位 */
                            CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                            return PHONE_NUMBER_LENGTH_TOO_LONG;
                        }
                        strcpy(truncated_number, p);
                        return PHONE_NUMBER_TYPE_MOBILE;
                    }
                }
                else
                {
                    /* 超长号码 */
                    CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                    return PHONE_NUMBER_LENGTH_TOO_LONG;
                }
            }
            else if(len < MINIMUM_LENGTH_OF_FIXED_NUMBER ||
                    (n == 2 && len < MAXIMUM_LENGTH_OF_FIXED_NUMBER))
            {
                /* 长度不够，号码非法 */
                CreateIllegalNumber(F_0086, F_zero, district, p, truncated_number);
                return PHONE_NUMBER_LENGTH_TOO_SHORT;
            }
            else 
            {
                strcat(truncated_number, p);
                return PHONE_NUMBER_TYPE_FIXED;
            }
        }
    }

    /* 第一个号码是1 */
    len = isValidPhoneNumber(p);
    if(len <= 0)
    {
        return PHONE_NUMBER_INVALID_NUMBER;
    }
    
    strcpy(truncated_number, p);
    if(len < MINIMUM_LENGTH_OF_SPECIAL_NUMBER)
    {
        return PHONE_NUMBER_LENGTH_TOO_SHORT;
    }
    
    if(0 == strncmp(p, "10", 2))
    {
        if(len < MINIMUM_LENGTH_OF_SERVICE_NUMBER)
            return PHONE_NUMBER_LENGTH_TOO_SHORT;
        
        if(len < MINIMUM_LENGTH_OF_MOBILE_NUMBER)
        {
            /* 公共服务号码, 如10086 */
            return PHONE_NUMBER_TYPE_SERVICE;
        }
        else if(len > MAXIMUM_LENGTH_OF_PHONE_NUMBER)
        {
            return PHONE_NUMBER_LENGTH_TOO_LONG;
        }
        else
        {
            /* 物联网卡号 */
            return PHONE_NUMBER_TYPE_MOBILE;
        }
    }
    else if(p[1] == '1' || p[1] == '2')
    {
        if(len > MAXIMUM_LENGTH_OF_PHONE_NUMBER)
            return PHONE_NUMBER_LENGTH_TOO_LONG;
        
        /* 11x,12x类特服号码 */
        return PHONE_NUMBER_TYPE_SPECIAL;
    }
    else
    {
        if(len < MINIMUM_LENGTH_OF_MOBILE_NUMBER)
            return PHONE_NUMBER_LENGTH_TOO_SHORT;
        
        if(len > MINIMUM_LENGTH_OF_MOBILE_NUMBER)
            return PHONE_NUMBER_LENGTH_TOO_LONG;
        
        /* 13-19开头的手机号码，只能是11位 */
        return PHONE_NUMBER_TYPE_MOBILE;
    }
}

#endif

