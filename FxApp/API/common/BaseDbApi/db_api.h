/*
 *****************************************************************************
 * File: db_api.h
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

#ifndef __SINICNET_DB_API_H__
#define __SINICNET_DB_API_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdio.h>
#include <time.h>
#include <stdarg.h>

#ifdef _DB_SQLITE3
#include <sqlite3.h>
#endif

#ifdef _DB_MYSQL
#include <mysql/mysql.h>
#include <mysql/mysqld_error.h>
#include <mysql/errmsg.h>
#endif


#ifndef BOOL
#define BOOL int
#endif

#ifndef TRUE
#define TRUE    1
#endif

#ifndef FALSE
#define FALSE   0
#endif

#ifndef UINT
#define UINT unsigned int
#endif
#ifndef UCHAR
#define UCHAR unsigned char
#endif
#ifndef ULONG
#define ULONG unsigned long
#endif

#ifdef DEBUG
#define DB_PRINT(fmt, ...)  fprintf(stderr, fmt, ##__VA_ARGS__)
#else
#define DB_PRINT(fmt, ...)  
#endif 


#define DB_FILE_NAME                "emmas.db"
#define MAX_LINE                    1000
#define MAX_SQL_LEN                 (2048 * 5)
#define DB_TIMEOUT                  1800

/*========================= SQL CONSTRUCT START ********************************/
/*
 *  Name     : va_string_list
 *  Function : concatenate each item separate by the separator.
 *  Parameter:
 *      separator   --- separator of each item
 *      dest        --- the final resut of concatenation
 *      src         --- items to be concatenated
 *  Return   :
 *      NULL        --- run error
 *      not NULL    --- succeed
 *  Example  :
 *  va_string_list( ",", dest, "item1", "item2", NULL );
 *  dest = "item1, item2"
 */
char *va_string_list(const char *separator, char *dest,
             const char *src, ...);

/* concat string, items separated by comma. */
#define concat_by_comma(dest,item,...) \
    va_string_list(",", dest, item, ##__VA_ARGS__)

/* concat string, items separated by "AND". */
#define concat_by_and(dest,item,...) \
    va_string_list("and", dest, item, ##__VA_ARGS__)

/* select column list */
#define select_column_list(dest, column, ...) \
    concat_by_comma(dest, column, ##__VA_ARGS__)

/* select table list */
#define select_table_list(dest, table, ...) \
    concat_by_comma(dest, table, ##__VA_ARGS__)

/* select condition list */
#define select_where_condition(dest, condition, ...) \
    concat_by_and(dest, condition, ##__VA_ARGS__)

/* insert column list */
#define insert_column_list(dest, column, ...) \
    concat_by_comma(dest, column, ##__VA_ARGS__)

/* insert value list*/
#define insert_value_list(dest, value, ...) \
    concat_by_comma(dest, value, ##__VA_ARGS__)

/* update set list */
#define update_assignment_list(dest, set, ...) \
    concat_by_comma(dest, set, ##__VA_ARGS__)

/* update condition list */
#define update_where_condition(dest, condition, ...) \
    concat_by_and(dest, condition, ##__VA_ARGS__)


/* 
 * select statement: 
 *  SELECT distinct_opt columns
 *  FROM tables
 *  WHEE conditions IN/EXISTS sub_select_sql
 *  GROUP BY groupby
 *  HAVING having
 *  ORDER By orderby
 *  other
 */
struct select_sql
{
    BOOL    distinct_opt;           /* distinct or not */
    char    columns[MAX_SQL_LEN+1];     
    char    library[MAX_SQL_LEN+1];      
    char    tables[MAX_SQL_LEN+1];      
    char    force_index[MAX_SQL_LEN+1];  /* force index s */
    char    conditions[MAX_SQL_LEN+1];  /* where conditions */
    struct  select_sql *sub_select_sql; /* sub select statement */
    char    group_by[MAX_SQL_LEN+1];
    char    having[MAX_SQL_LEN+1];  
    char    order_by[MAX_SQL_LEN+1];        
    char    other[MAX_SQL_LEN+1];       /* other situation */
    BOOL    no_cache;
};

static inline void init_select_sql_entry(struct select_sql *select_entry)
{
    select_entry->distinct_opt = FALSE;
    select_entry->columns[0] = '\0';
    select_entry->library[0] = '\0';
    select_entry->tables[0] = '\0';
    select_entry->conditions[0] = '\0';
    select_entry->group_by[0] = '\0';
    select_entry->having[0] = '\0';
    select_entry->order_by[0] = '\0';
    select_entry->other[0] = '\0';
    select_entry->sub_select_sql = NULL;
}

/*
 *  Name     : construct_select_sql
 *  Function : construct select sql
 *  SELECT distinct_opt columns
 *      FROM tables
 *      WHEE conditions IN/EXISTS sub_select_sql
 *      GROUP BY groupby
 *      HAVING having
 *      ORDER By orderby
 *      other
 *  Parameter:
 *      sql         --- final sql
 *      sql_ptr     --- pointer to struct select_sql
 *  Return   :
 *      not NULL    --- succeed
 */
char *construct_select_sql( char *sql, const struct select_sql *sql_ptr);

/*
 * insert statement:
 *  INSERT INTO table(columns) VALUES(values) 
 */
struct insert_sql
{
    long    entries;
    char    library[MAX_SQL_LEN+1];      
    char    table[MAX_SQL_LEN+1];   
    char    columns[MAX_SQL_LEN+1];
    char    values[MAX_SQL_LEN+1];
};

/*
 *  Name     : construct_insert_sql
 *  Function : construct insert sql.
 *      INSERT INTO table(columns) VALUES(values)
 *  Parameter:
 *      sql         --- final sql
 *      sql_ptr     --- pointer to struct insert_sql
 *  Return   :
 *      NULL        --- run error
 *      not NULL    --- succeed
 */
char *construct_insert_sql( char *sql, const struct insert_sql *sql_ptr );

/*
 * update statement:
 *  UPDATE table SET set WHERE conditions 
 */
struct update_sql
{
    char    library[MAX_SQL_LEN+1];      
    char    table[MAX_SQL_LEN+1];
    char    set[MAX_SQL_LEN+1];
    char    conditions[MAX_SQL_LEN+1];
};

/*
 *  Name     : construct_update_sql
 *  Function : construct update sql.
 *      UPDATE table SET set WHERE conditions 
 *  Parameter:
 *      sql     --- final sql
 *      sql_ptr     --- pointer to struct update_sql
 *  Return   :
 *      NULL        --- run error
 *      not NULL    --- succeed
 */
char *construct_update_sql(char *sql, const struct update_sql *sql_ptr );

/*
 * delete statement:
 *  DELETE FROM table WHERE condtions IN/EXISTS sub_select_sql
 */
struct delete_sql
{
    char    library[MAX_SQL_LEN+1];      
    char    table[MAX_SQL_LEN+1];
    char    conditions[MAX_SQL_LEN+1];
    struct select_sql *sub_select_sql;
};

/*
 *  Name     : construct_delete_sql
 *  Function : construct delete sql.
 *  DELETE FROM table WHERE condtions IN/EXISTS sub_select_sql
 *  Parameter:
 *  sql     --- final sql
 *  sql_ptr     --- pointer to struct delete_sql
 *  Return   :
 *  not NULL    --- succeed
 */
char *construct_delete_sql(char *sql, const struct delete_sql *sql_ptr );

/*========================= SQL CONSTRUCT END ********************************/

#define DB_RET_NO_ERROR             0
#define DB_RET_ERROR_BASE_NO        (CR_ERROR_LAST+1)       // 2060

enum
{
    DB_ERROR_CODE_PARAMETER_ERROR = DB_RET_ERROR_BASE_NO,   // 2060
    DB_ERROR_CODE_NO_OBJCETS_LEFT,
    DB_ERROR_CODE_CONNECT_DATABASE_FAILED,
    DB_ERROR_CODE_BUFFER_NO_ENOUGH_SPACE,
    DB_ERROR_CODE_INVALID_ARGUMENT,    
    DB_ERROR_CODE_MAXIMUM_NUMBER,                           // 2065
    DB_ERROR_CODE_CONSTRUCT_CMD_ERROR,
    DB_ERROR_CODE_MEMORY_ALLOC_FAILED,
    DB_ERROR_CODE_MYSQL_BUFFER_ABNORMAL,
    DB_ERROR_CODE_MYSQL_NO_ENTRY,
    DB_ERROR_CODE_MYSQL_DUPLICATED,                         // 2070
    DB_ERROR_CODE_MYSQL_ENTRIES_ABNORMAL,
    DB_ERROR_CODE_ACCESS_VERSION_ERROR,
    DB_ERROR_CODE_BASE_MAX_CODE,
    
};


/*========================= SQLITE3 START ===============================*/
#ifdef _DB_SQLITE3
#define DB_RET_CONSTRAINT_ERROR     SQLITE_CONSTRAINT 

/* END:   Added by lixin, 2012/8/20   PN:TianyiVideo API */
sqlite3 *SinicDlnaDbHandle();
sqlite3 *SinicDlnaDbOpen(unsigned char *path);
char *SinicDlnaDataRootPath();

/*
 ************************************************************
 ************************************************************
 **                                                        **
 **     Definition And Function Declaration of Database    **  
 **                                                        **
 ************************************************************
 ************************************************************
 */



/*  open sqlite3 database. */
#define DB_OPEN(FileRoot, db)\
    DbOpenTimeFree((FileRoot),(db))

/*  close sqlite3 database. */
#define DB_CLOSE(db)\
    sqlite3_close(db)

#define DB_RET_BEGIN(ret, errmsg) \
do \
{ \
    ret = DB_EXEC( SinicDlnaDbHandle(), "BEGIN transaction;", 0, 0, &errmsg ); \
} while(0)

#define DB_RET_COMMIT(ret, errmsg) \
do \
{ \
    ret = DB_EXEC( SinicDlnaDbHandle(), "COMMIT transaction;", 0, 0, &errmsg ); \
} while(0)
    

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
int DbOpenTimeFree(const char *zFilename, sqlite3 **ppDb );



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
int db_get_table_free ( sqlite3 *db, const char *zSql, char ***pazResult,
                        int *pnRow, int *pnColumn, char **pzErrmsg );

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
int sqlite3_exec_free( sqlite3 *db, const char *zSql, sqlite3_callback callback,
                        void *arg, char **pzErrmsg );
/*
 * Function: execute sql command on sqlite3 database. 
 * Parameters:
 *      db: An open database 
 *      cmd: SQL to be evaluated 
 *      p1: Callback function 
 *      p2: 1st argument to callback 
 *      p3: Error msg written here 
 */
#define DB_EXEC(db,cmd,p1,p2,p3)\
    sqlite3_exec_free((db),(cmd),(sqlite3_callback)(p1),(void *)(p2),(p3))

/*  get table from sqlite3 database. */
#define DB_GET_TABLE(db,cmd,p1,p2,p3,p4)\
    db_get_table_free((db),(cmd),(p1),(p2),(p3),(p4))

/*  free table which get from sqlite3 database. */
#define DB_FREE_TABLE(azResult)\
    sqlite3_free_table(azResult )


/* sqlite3 error report */
#define SQLITE_ERR_ACCESS(Err)\
do{\
    switch(Err)\
    {\
    case SQLITE_OK:\
        break;\
    case SQLITE_ERROR:\
        DB_PRINT("SQLITE_ERROR  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_ERROR;\
        break;\
    case SQLITE_INTERNAL:\
        DB_PRINT("SQLITE_INTERNAL  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_INTERNAL;\
        break;\
    case SQLITE_PERM:\
        DB_PRINT("SQLITE_PERM  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_PERM;\
        break;\
    case SQLITE_ABORT:\
        DB_PRINT("SQLITE_ABORT  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_ABORT;\
        break;\
    case SQLITE_BUSY:\
        DB_PRINT("SQLITE_BUSY  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_BUSY;\
        break;\
    case SQLITE_LOCKED:\
        DB_PRINT("SQLITE_LOCKED  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_LOCKED;\
        break;\
    case SQLITE_NOMEM:\
        DB_PRINT("SQLITE_NOMEM  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_NOMEM;\
        break;\
    case SQLITE_READONLY:\
        DB_PRINT("SQLITE_READONLY  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_READONLY;\
        break;\
    case SQLITE_INTERRUPT:\
        DB_PRINT("SQLITE_INTERRUPT  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_INTERRUPT;\
        break;\
    case SQLITE_IOERR:\
        DB_PRINT("SQLITE_IOERR  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_IOERR;\
        break;\
    case SQLITE_CORRUPT:\
        DB_PRINT("SQLITE_CORRUPT  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_CORRUPT;\
        break;\
    case SQLITE_NOTFOUND:\
        DB_PRINT("SQLITE_NOTFOUND  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_NOTFOUND;\
        break;\
    case SQLITE_FULL:\
        DB_PRINT("SQLITE_FULL  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_FULL;\
        break;\
    case SQLITE_CANTOPEN:\
        DB_PRINT("SQLITE_CANTOPEN  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_CANTOPEN;\
        break;\
    case SQLITE_PROTOCOL:\
        DB_PRINT("SQLITE_PROTOCOL  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_PROTOCOL;\
        break;\
    case SQLITE_EMPTY:\
        DB_PRINT("SQLITE_EMPTY  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_EMPTY;\
        break;\
    case SQLITE_SCHEMA:\
        DB_PRINT("SQLITE_SCHEMA  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_SCHEMA;\
        break;\
    case SQLITE_TOOBIG:\
        DB_PRINT("SQLITE_TOOBIG  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_TOOBIG;\
        break;\
    case SQLITE_CONSTRAINT:\
        DB_PRINT("SQLITE_CONSTRAINT  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_CONSTRAINT;\
        break;\
    case SQLITE_MISMATCH:\
        DB_PRINT("SQLITE_MISMATCH  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_MISMATCH;\
        break;\
    case SQLITE_MISUSE:\
        DB_PRINT("SQLITE_MISUSE  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_MISUSE;\
        break;\
    case SQLITE_NOLFS:\
        DB_PRINT("SQLITE_NOLFS  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_NOLFS;\
        break;\
    case SQLITE_AUTH:\
        DB_PRINT("SQLITE_AUTH  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_AUTH;\
        break;\
    case SQLITE_ROW:\
        DB_PRINT("SQLITE_ROW  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_ROW;\
        break;\
    case SQLITE_DONE:\
        DB_PRINT("SQLITE_DONE  FILE:%s      LINE:%d \n",__FILE__,__LINE__);\
        errcode = SQLITE_DONE;\
        break;\
    default:\
        DB_PRINT("SQLITE_???  LINE:%d    ErrNum:%d \n",__LINE__,(S32)Err);\
        errcode = SQLITE_ERR_UNKNOW;\
        break;\
    }\
}while(0)           
#endif /* _DB_SQLITE3 */

/*=============================== MYSQL START ================================*/
#ifdef _DB_MYSQL

#define	EMAS_MYSQL_HOST			"localhost"
#define	EMAS_MYSQL_USERNAME		"root"
#define	EMAS_MYSQL_PASSWORD		"123456"
#define	EMAS_MYSQL_DATABASE		"test"
#define	EMAS_MYSQL_PORT			3306

#define EMAS_MYSQL_OBJECT_MAX_NUM   256

enum
{
    DB_CONNECT_EXCEPTION = 0,
    DB_SERVER_EXCEPTION,
};

int DbMysqlInit(int (*ExceptionalCallback)(unsigned long, int, char *));
int DbMysqlOpen(MYSQL **ppDb, char *host, char *user, char *pass,
                              char *db_name, unsigned short port,
                              void (*Callback)(unsigned long));
int DbMysqlOpenWithPData(MYSQL **ppDb, char *host, char *user, char *pass,
                         char *db_name, unsigned short port,
                         void (*Callback)(unsigned long), unsigned long p_data);
int DbMysqlExecute(MYSQL *pDb, const char *sql);

int DbMysqlGetTable(MYSQL *pDb, MYSQL_RES **res);

int DbMysqlFreeResult(MYSQL_RES *res);

int DbMysqlClose(MYSQL *pDb);

int DbMysqlAffectedResult(MYSQL *pDb);

static inline int DbMysqlGetLastInsertId(MYSQL *pDb, unsigned long *newId)
{
    if(NULL == pDb )
        return DB_ERROR_CODE_INVALID_ARGUMENT;
#if 1
    *newId = mysql_insert_id(pDb);
    return 0;
#else
    ret = DbMysqlExecute(pDb, "SELECT @@identity AS newId");
    if(ret)
        return ret;

    ret = DbMysqlGetTable(pDb, &res);
    if(ret)
        return ret;

    row_num = mysql_num_rows(res);
    if(row_num == 1)
    {
        Row = mysql_fetch_row(res);
        if(Row[0])
            *newId = atol(Row[0]);
    }
    return DbMysqlFreeResult(res);
#endif
}

#endif /* _DB_MYSQL */
/*=============================== MYSQL END ================================*/


#ifdef __cplusplus
}
#endif

#endif

