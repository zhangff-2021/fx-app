/*
 *****************************************************************************
 * File: db_api.c
 *
 * Description: header file for sqlite3 database api.        
 * Create Date: 2012-07-12
 * Created By : Chen Guohui
 * 
 * Copyright @ 2012 SinicNet. All Rights Reserved.
 *
 * CONFIDENTIALITY AND LIMITED USE
 *
 * This software, including any software of third parties embodied herein,
 * contains information and concepts which are confidential to SinicNet
 * and such third parties. This software is licensed for use
 * solely in accordance with the terms and conditions of the applicable
 * license agreement with SinicNet or its authorized distributor.
 *****************************************************************************
 */


#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "db_api.h"
#ifdef _DB_MYSQL
#include <mysql/mysqld_error.h>
#include <mysql/errmsg.h>
#endif

/*
 *  Name     : va_string_list
 *  Function : concatenate each item separate by the separator.
 *  Parameter:
 *      separator   --- separator of each item
 *      dest        --- the final resut of concatenation
 *      src     --- items to be concatenated
 *  Return   :
 *      NULL        --- failed
 *      not NULL    --- succeed
 */
char *va_string_list(const char *separator, char *dest, const char *src, ...)
{
    if (NULL == dest || NULL == src) 
    {
        return NULL;
    }

    va_list ap;
    const char *next_arg = src;

    dest[0] = '\0';
    va_start(ap, src);
    do
    {
        strncat(dest, next_arg, MAX_SQL_LEN);
        next_arg = va_arg(ap, char *);
        if (NULL != next_arg) 
        {
            if (0 == strcmp(separator, ",")) 
            {
                strncat(dest, ", ", MAX_SQL_LEN);
            } 
            else if (0 == strcmp(separator, "and")) 
            {
                strncat(dest, " and ", MAX_SQL_LEN);
            } else 
            {
                return NULL;
            }
        }
    } while (next_arg);
    va_end(ap);

    return dest;
}

/*
 *  Name     : construct_select_sql
 *  Function : construct select sql
 *      SELECT distinct_opt columns
 *      FROM tables
 *      FORCE INDEX (force_index)
 *      WHEE conditions IN/EXISTS sub_select_sql
 *      GROUP BY groupby
 *      HAVING having
 *      ORDER By orderby
 *      other
 *  Parameter:
 *      sql     --- final sql
 *      sql_ptr     --- pointer to struct select_sql
 *  Return   :
 *      NULL        --- failed
 *      not NULL    --- succeed
 */
char *construct_select_sql(char *sql, const struct select_sql *sql_ptr)
{
    if (NULL == sql_ptr || '\0' == sql_ptr->columns[0]
            || '\0' == sql_ptr->tables[0]) 
    {
        return NULL;
    }

    sql[0] = '\0';
    if(sql_ptr->no_cache)
        strncat(sql, "select SQL_NO_CACHE ", MAX_SQL_LEN );
    else
        strncat(sql, "select ", MAX_SQL_LEN );

    if (TRUE == sql_ptr->distinct_opt) 
    {
        strncat(sql, "distinct ", MAX_SQL_LEN );
    }
    strncat(sql, sql_ptr->columns, MAX_SQL_LEN );
    strncat(sql, " from ", MAX_SQL_LEN );
    if(sql_ptr->library[0] != '\0')
    {
        strncat(sql, sql_ptr->library, MAX_SQL_LEN );
        strncat(sql, ".", 1 );
    }
    else
    {
#if defined(DEFAULT_DATABSE_NAME)
        strncat(sql, DEFAULT_DATABSE_NAME, MAX_SQL_LEN);
        strncat(sql, ".", 1 );
#endif
    }
    strncat(sql, sql_ptr->tables, MAX_SQL_LEN );

    if ('\0' != sql_ptr->force_index[0]) 
    {
        strncat(sql, " FORCE INDEX(", MAX_SQL_LEN );
        strncat(sql, sql_ptr->force_index, MAX_SQL_LEN );
        strncat(sql, ")", MAX_SQL_LEN );
    }

    if ('\0' != sql_ptr->conditions[0]) 
    {
        strncat(sql, " where ", MAX_SQL_LEN );
        strncat(sql, sql_ptr->conditions, MAX_SQL_LEN );
    }

    /*
     * when where conditions appears "IN" or "EXISTS",
     * it's possible to use sub_select_sql
     */
    if (NULL != sql_ptr->sub_select_sql) 
    {
        /* construct sub_select_sql */
    }

    if ('\0' != sql_ptr->group_by[0]) 
    {
        strncat( sql, " ", MAX_SQL_LEN );
        strncat(sql, sql_ptr->group_by, MAX_SQL_LEN );
    }
    if ('\0' != sql_ptr->having[0]) 
    {
        strncat( sql, " ", MAX_SQL_LEN );
        strncat(sql, sql_ptr->having, MAX_SQL_LEN );
    }
    if ('\0' != sql_ptr->order_by[0]) 
    {
        strncat( sql, " ", MAX_SQL_LEN );
        strncat(sql, sql_ptr->order_by, MAX_SQL_LEN );
    }
    /* the other usage */
    if ('\0' != sql_ptr->other[0]) 
    {
        strncat( sql, " ", MAX_SQL_LEN );
        strncat(sql, sql_ptr->other, MAX_SQL_LEN );
    }

    return sql;
}

/*
 *  Name     : construct_insert_sql
 *  Function : construct insert sql.
 *      INSERT INTO table(columns) VALUES(values)
 *  Parameter:
 *      sql     --- final sql
 *      sql_ptr     --- pointer to struct insert_sql
 *  Return   :
 *      NULL        --- failed
 *      not NULL    --- succeed
 */
char *construct_insert_sql(char *sql, const struct insert_sql *sql_ptr)
{
    if (NULL == sql_ptr || '\0' == sql_ptr->table[0]
            || '\0' == sql_ptr->columns[0]
            || '\0' == sql_ptr->values[0]) 
    {
        return NULL;
    }

    sql[0] = '\0';
    strncat(sql, "insert into ", MAX_SQL_LEN );
    if(sql_ptr->library[0] != '\0')
    {
        strncat(sql, sql_ptr->library, MAX_SQL_LEN );
        strncat(sql, ".", 1 );
    }
    else
    {
#if defined(DEFAULT_DATABSE_NAME)
        strncat(sql, DEFAULT_DATABSE_NAME, MAX_SQL_LEN);
        strncat(sql, ".", 1 );
#endif
    }
    strncat(sql, sql_ptr->table, MAX_SQL_LEN );
    strncat(sql, "(", MAX_SQL_LEN );
    strncat(sql, sql_ptr->columns, MAX_SQL_LEN );
    strncat(sql, ") values (", MAX_SQL_LEN );
    strncat(sql, sql_ptr->values, MAX_SQL_LEN );
    strncat(sql, ")", MAX_SQL_LEN );

    return sql;
}

/*
 *  Name     : construct_update_sql
 *  Function : construct update sql.
 *      UPDATE table SET set WHERE conditions 
 *  Parameter:
 *      sql     --- final sql
 *      sql_ptr     --- pointer to struct update_sql
 *  Return   :
 *      NULL        --- failed
 *      not NULL    --- succeed
 */
char *construct_update_sql(char *sql, const struct update_sql *sql_ptr)
{
    if (NULL == sql_ptr || '\0' == sql_ptr->table[0]
            || '\0' == sql_ptr->set) 
    {
        return NULL;
    }

    sql[0] = '\0';
    strncat(sql, "update ", MAX_SQL_LEN );
    if(sql_ptr->library[0] != '\0')
    {
        strncat(sql, sql_ptr->library, MAX_SQL_LEN );
        strncat(sql, ".", 1 );
    }
    else
    {
#if defined(DEFAULT_DATABSE_NAME)
        strncat(sql, DEFAULT_DATABSE_NAME, MAX_SQL_LEN);
        strncat(sql, ".", 1 );
#endif
    }
    strncat(sql, sql_ptr->table, MAX_SQL_LEN );
    strncat(sql, " set ", MAX_SQL_LEN );
    strncat(sql, sql_ptr->set, MAX_SQL_LEN );
    if ('\0' != sql_ptr->conditions[0]) 
    {
        strncat(sql, " where ", MAX_SQL_LEN );
        strncat(sql, sql_ptr->conditions, MAX_SQL_LEN );
    }

    return sql;
}

/*
 *  Name     : construct_delete_sql
 *  Function : construct delete sql.
 *      DELETE FROM table WHERE condtions IN/EXISTS sub_select_sql
 *  Parameter:
 *      sql     --- final sql
 *      sql_ptr     --- pointer to struct delete_sql
 *  Return   :
 *      NULL        --- failed
 *      not NULL    --- succeed
 */
char *construct_delete_sql(char *sql, const struct delete_sql *sql_ptr)
{
    if (NULL == sql || NULL == sql_ptr || '\0' == sql_ptr->table[0]) 
    {
        return NULL;
    }

    sql[0] = '\0';
    strncat(sql, "delete from ", MAX_SQL_LEN );
    if(sql_ptr->library[0] != '\0')
    {
        strncat(sql, sql_ptr->library, MAX_SQL_LEN );
        strncat(sql, ".", 1 );
    }
    else
    {
#if defined(DEFAULT_DATABSE_NAME)
        strncat(sql, DEFAULT_DATABSE_NAME, MAX_SQL_LEN);
        strncat(sql, ".", 1 );
#endif
    }
    strncat(sql, sql_ptr->table, MAX_SQL_LEN );
    if ('\0' != sql_ptr->conditions[0]) 
    {
        strncat(sql, " where ", MAX_SQL_LEN );
        strncat(sql, sql_ptr->conditions, MAX_SQL_LEN );
    }

    return sql;
}


/*==================== SQLITE3 START =========================*/

#ifdef _DB_SQLITE3
/*
 *  Name     : DbOpenTimeFree
 *  Function : open sqlite3 databsse.
 *  Parameter:
 *      zFilename   --- database pathname
 *      ppDb        --- database descriptor
 *  Return   :
 *      0           --- succeed
 *      >0          --- failed
 */
int DbOpenTimeFree(const char *zFilename, sqlite3 **ppDb )
{
    static BOOL db_log_is_registered = FALSE;
    if(!db_log_is_registered)
    {
        /*
           osInitLog();
           osRegLogModule( IAG_MODULE_DATABASE, "Database API" );
         */
        db_log_is_registered = TRUE;
    }

    int rc = sqlite3_open(zFilename,ppDb);
    if(DB_RET_NO_ERROR != rc)
    {
        if(*ppDb)
        {
            sqlite3_close(*ppDb);
            *ppDb = NULL;
        }
        return rc;
    }
    else
    {
        sqlite3_busy_timeout(*ppDb,5000);
        return 0;
    }
#if 0
    /* Add this for higher insert speed */
    rc = sqlite3_exec(*ppDb, "PRAGMA synchronous = OFF;", 0, 0, 0);
    if(DB_RET_NO_ERROR != rc)
    {
        if(*ppDb)
        {
            sqlite3_close(*ppDb);
            *ppDb = NULL;
        }
        return rc;
    }
    else
    {
        sqlite3_busy_timeout(*ppDb,5000);
        return 0;
    }
#endif
}

/*
 *  Name     : db_get_table_free
 *  Function : get table from sqlite3 database.
 *  Parameter:
 *      db          --- An open database
 *      zSql        --- SQL to be evaluated 
 *      pazResult   --- Results of the query
 *      pnRow       --- Number of result rows written here
 *      pnColumn    --- Number of result columns written here
 *      pzErrmsg    --- Error msg written here
 *  Return   :
 *      0           --- succeed
 *      >0          --- failed
 */
int db_get_table_free(sqlite3 *db, const char *zSql, char ***pazResult,
        int *pnRow, int *pnColumn, char **pzErrmsg)
{
    int rc = sqlite3_get_table(db, zSql, pazResult,
            pnRow, pnColumn, pzErrmsg);
    if(DB_RET_NO_ERROR != rc)
    {
        sqlite3_free_table(*pazResult);
        *pazResult = NULL;
#ifdef DEBUG
        printf("Info: %s\n", zSql);
        printf("Error code : %d\n", rc);
        if(NULL != pzErrmsg)
        {
            printf("Error: %s \n", *pzErrmsg);
        }
#endif
        if(NULL != pzErrmsg)
        {
            sqlite3_free(*pzErrmsg);
            *pzErrmsg = NULL;
        }
    }

    return rc;
}

/*
 *  Name     : sqlite3_exec_free
 *  Function : One-Step Query Execution Interface
 *  Parameter: 
 *      db          --- An open database
 *      zSql        --- SQL to be evaluated 
 *      callback    --- Callback function 
 *      arg         --- 1st argument to callback
 *      pzErrmsg    --- Error msg written here
 *  Return   :
 *      0           --- succeed
 *      >0          --- failed
 */
int sqlite3_exec_free( sqlite3 *db, const char *zSql,
        sqlite3_callback callback, void *arg, char **pzErrmsg )
{
    int rc = sqlite3_exec(db, zSql, callback, arg, pzErrmsg);
    if(DB_RET_NO_ERROR != rc)
    {

        printf("Info: %s\n", zSql);
        printf("Error code : %d\n", rc);
        if(NULL != pzErrmsg)
        {
            printf("Error: %s \n", *pzErrmsg);
            sqlite3_free(*pzErrmsg);
            *pzErrmsg = NULL;            
        }
    }

    return rc;

}

#endif /* _DB_SQLITE3 */
/*==================== SQLITE3 END =========================*/


/*==================== MYSQL START =========================*/
#ifdef _DB_MYSQL
//static MYSQL mysql;
//static BOOL mysql_init_done = FALSE;
//static void (*DbOpenCallback)(unsigned long) = NULL;

struct mysql_object
{
    MYSQL mysql;
    BOOL mysql_init_done;
    BOOL mysql_connected;
    void (*DbOpenCallback)(unsigned long);
    unsigned long private_data;
};

static BOOL mysql_objects_init_done = FALSE;
static struct mysql_object  mysql_objects[EMAS_MYSQL_OBJECT_MAX_NUM];
static pthread_mutex_t mysql_mutex = PTHREAD_MUTEX_INITIALIZER;
static int (*DbExceptionalCallback)(unsigned long, int, char *) = NULL;

int DbMysqlInit(int (*ExceptionalCallback)(unsigned long, int, char *))
{
    int i;
    pthread_mutex_lock(&mysql_mutex);
    if(!mysql_objects_init_done)
    {
        for(i=0; i<EMAS_MYSQL_OBJECT_MAX_NUM; i++)
        {
            mysql_objects[i].mysql_connected = FALSE;
            mysql_objects[i].mysql_init_done = FALSE;
            mysql_objects[i].DbOpenCallback = NULL;
            mysql_objects[i].private_data = 0;
        }
        mysql_objects_init_done = TRUE;
        DbExceptionalCallback = ExceptionalCallback;
    }
    pthread_mutex_unlock(&mysql_mutex);
    return 0;
}

static int DbMysqlExceptionNotice(unsigned long time, int type, char *msg)
{
    int ret = 0;
    if(DbExceptionalCallback)
        ret = DbExceptionalCallback(time, type, msg);

    return ret;
}

int DbMysqlOpenWithPData(MYSQL **ppDb, char *host, char *user, char *pass,
                         char *db_name, unsigned short port,
                         void (*Callback)(unsigned long), unsigned long p_data)
{
    char value = 0;
    int i, n;
    char err_msg[256];
    unsigned long err_time;
    
    /* mysql variables delcrations */
    if( NULL == ppDb )
    {
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    }

    pthread_mutex_lock(&mysql_mutex);
    if(!mysql_objects_init_done)
    {
        for(i=0; i<EMAS_MYSQL_OBJECT_MAX_NUM; i++)
        {
            mysql_objects[i].mysql_connected = FALSE;
            mysql_objects[i].mysql_init_done = FALSE;
            mysql_objects[i].DbOpenCallback = NULL;
            mysql_objects[i].private_data = 0;
        }
        mysql_objects_init_done = TRUE;
    }

    for(i=0; i<EMAS_MYSQL_OBJECT_MAX_NUM; i++)
    {
        if(!mysql_objects[i].mysql_connected)
            break;
    }

    if(i == EMAS_MYSQL_OBJECT_MAX_NUM)
    {
        pthread_mutex_unlock(&mysql_mutex);
        return DB_ERROR_CODE_NO_OBJCETS_LEFT;
    }

    n = i;
    
    /* connect to local mysql db server */
    if(!mysql_objects[n].mysql_init_done)
    {
        if( NULL == mysql_init(&mysql_objects[n].mysql) )
        {
            pthread_mutex_unlock(&mysql_mutex);
            return DB_ERROR_CODE_BUFFER_NO_ENOUGH_SPACE;
        }
        mysql_objects[n].mysql_init_done = TRUE;
        mysql_objects[n].private_data = (unsigned long)&mysql_objects[n].mysql;
        printf("[%d - DbMysqlOpen]: mysql object %d initialized\n", getpid(), n);
        mysql_options(&mysql_objects[n].mysql,
                      MYSQL_OPT_RECONNECT, (char *)&value);
    }

    *ppDb = mysql_real_connect (
                        &mysql_objects[n].mysql,     // MYSQL struct
                        host,       // local host
                        user,       // db username 
                        pass,       // db password
                        db_name,    // database
                        port,       // database port
                        NULL,       // connection type 
                        0           // ODBC database flag
                        );  

    if( !*ppDb )
    {
        fprintf( stderr, "Couldn't connetc to engine!\n%s\n\n",
                         mysql_error(&mysql_objects[n].mysql));
        perror("Open mysql error");
        pthread_mutex_unlock(&mysql_mutex);
        err_time = time(NULL);
        memset(err_msg, 0 , sizeof(err_msg));
        strcpy(err_msg, "数据库连接失败 Couldn't connetc to Mysql");
        DbMysqlExceptionNotice(err_time, DB_CONNECT_EXCEPTION, err_msg);
        return DB_ERROR_CODE_CONNECT_DATABASE_FAILED;
    }

    printf("[%d - DbMysqlOpen]: mysql object %d connected\n", getpid(), n);
    mysql_objects[n].mysql_connected = TRUE;
    if(Callback)
    {
        mysql_objects[n].DbOpenCallback = Callback;
        if(p_data)
            mysql_objects[n].private_data = p_data;
        else
            mysql_objects[n].private_data = (unsigned long)*ppDb;
    }
    mysql_options(*ppDb, MYSQL_OPT_RECONNECT, (char *)&value);
    DbMysqlExecute(*ppDb, "set names 'utf8'");
    DbMysqlExecute(*ppDb, "set sql_mode='NO_ZERO_IN_DATE,ERROR_FOR_DIVISION_BY_ZERO,NO_AUTO_CREATE_USER,NO_ENGINE_SUBSTITUTION'");

    pthread_mutex_unlock(&mysql_mutex);
    return DB_RET_NO_ERROR;
}

int DbMysqlOpen(MYSQL **ppDb, char *host, char *user, char *pass,
                              char *db_name, unsigned short port,
                              void (*Callback)(unsigned long))
{
    return DbMysqlOpenWithPData(ppDb, host, user, pass, db_name, port, Callback, 0);
}

int DbMysqlClose(MYSQL *pDb)
{
    int i;
    if( NULL == pDb )
    {
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    }

    pthread_mutex_lock(&mysql_mutex);
    for(i=0; i<EMAS_MYSQL_OBJECT_MAX_NUM; i++)
    {
        if(mysql_objects[i].mysql_connected && pDb == (&mysql_objects[i].mysql))
        {
            break;
        }
    }

    if(i<EMAS_MYSQL_OBJECT_MAX_NUM)
    {
        printf("[%d - MysqlClose]: mysql object %d closed\n", getpid(), i);
        mysql_close(pDb);
//        mysql_thread_end();
        mysql_objects[i].mysql_init_done = FALSE;
        mysql_objects[i].mysql_connected = FALSE;
    }
    pthread_mutex_unlock(&mysql_mutex);
    return DB_RET_NO_ERROR;
}

int DbMysqlExecute(MYSQL *pDb, const char *sql)
{
    char err_msg[256];
    unsigned long err_time;
    int ret, err_no = 0;
    if( NULL == pDb || NULL == sql )
    {
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    }

    ret = mysql_real_query(pDb, sql, strlen(sql));
    if(ret)
    {
        err_no = mysql_errno(pDb);
        if( err_no == CR_SERVER_LOST || err_no == CR_SERVER_GONE_ERROR ||
            err_no == CR_CONN_HOST_ERROR || err_no == CR_CONNECTION_ERROR ||
            err_no == ER_SERVER_SHUTDOWN || err_no == CR_COMMANDS_OUT_OF_SYNC
            )
        {
            int i;
            void (*DbOpenCallback)(unsigned long) = NULL;
            unsigned long private_data = 0;

            err_time = time(NULL);
            memset(err_msg, 0 , sizeof(err_msg));
            sprintf(err_msg, "数据库操作失败 mysql_errno[%d]", err_no);
            DbMysqlExceptionNotice(err_time, DB_SERVER_EXCEPTION, err_msg);
            
            pthread_mutex_lock(&mysql_mutex);
            for(i=0; i<EMAS_MYSQL_OBJECT_MAX_NUM; i++)
            {
                if(mysql_objects[i].mysql_connected && pDb == (&mysql_objects[i].mysql))
                {
                    printf("[%d - DbMysqlExecute]: mysql object %d error: %s\n",
                            getpid(), i, mysql_error(pDb));
                    break;
                }
            }
            if(i<EMAS_MYSQL_OBJECT_MAX_NUM)
            {
                DbOpenCallback = mysql_objects[i].DbOpenCallback;
                private_data = mysql_objects[i].private_data;
            }
            pthread_mutex_unlock(&mysql_mutex);
            
            if(DbOpenCallback)
            {
                DbOpenCallback(private_data);
            }
        }
    }
    return err_no;
}

int DbMysqlFreeResult(MYSQL_RES *res)
{
    if(res)
        mysql_free_result(res);
    return DB_RET_NO_ERROR;
}


int DbMysqlGetTable(MYSQL *pDb, MYSQL_RES **res)
{
	
	if( NULL == pDb || NULL == res )
	{
		return DB_ERROR_CODE_INVALID_ARGUMENT;
	}
	*res = mysql_store_result(pDb);
	return DB_RET_NO_ERROR;
}

int DbMysqlAffectedResult(MYSQL *pDb)
{
    if(pDb)
        return mysql_affected_rows(pDb);
    return DB_RET_NO_ERROR;
}

#endif /* _DB_MYSQL */
/*==================== MYSQL START =========================*/

