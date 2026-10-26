/*
 *  BaseRbTree.c
 */
#include<pthread.h>
#include<unistd.h>
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include <sys/time.h>
#include <errno.h>
#include "BaseRbTree.h"
#include "MemoryAllocFunctionDefinition.h"

typedef struct
{
    pthread_mutex_t	mutex;
    BOOL            isUsed;
    int             t_index;
    struct rb_root	root;

    int             private_data_len;
    unsigned long	mem_alloc_failed;
    unsigned long	node_num;
    int             (*match_func)(unsigned long, const char*);
    int             (*update_func)(unsigned long, int, unsigned long, char *);
    int             (*free_data_func)(const char *);
} BASE_RBTREE_HEADER;

typedef struct
{
    BASE_RBTREE_HEADER *group_rb_trees;
    int offset;
    int number;
} BASE_RBTREE_GROUP;

#define BASE_RBTREE_NUM_PER_GROUP   64
#define BASE_RBTREE_GROUP_MAX_NUM   64

typedef struct
{
    BASE_RBTREE_GROUP rb_tree_group[BASE_RBTREE_GROUP_MAX_NUM];
    int rb_trees_max_num;
} BASE_RBTREE_ROOT_DATA;

static BASE_RBTREE_ROOT_DATA base_rb_tree_root;
static pthread_mutex_t base_rbtree_global_mutex = PTHREAD_MUTEX_INITIALIZER;
static BOOL isBaseRbtreeInitialized = FALSE;

typedef struct
{
    struct rb_node  node;
    char            data[0];
} BASE_RBTREE_NODE;

static inline int InitRbTreeGroup(BASE_RBTREE_GROUP *rb_tree_group)
{
    int i, size;
    BASE_RBTREE_HEADER *base_rb_tree = NULL;
    
    if(NULL == rb_tree_group)
        return BASE_RBTREE_INVALID_ARGUMENT;

    /* 红黑树组分配空间，并进行初始化 */
    size = sizeof(BASE_RBTREE_HEADER)*BASE_RBTREE_NUM_PER_GROUP;
    rb_tree_group->group_rb_trees = FxMalloc(size);
    if(NULL == rb_tree_group->group_rb_trees)
        return BASE_RBTREE_MEM_ALLOC_FAILED;

    rb_tree_group->offset = base_rb_tree_root.rb_trees_max_num;
    rb_tree_group->number = BASE_RBTREE_NUM_PER_GROUP;
    memset(rb_tree_group->group_rb_trees, 0, size);

    /* 对组内的每个红黑树进行初始化 */
    for(i=0; i<rb_tree_group->number; i++)
    {
        base_rb_tree = &rb_tree_group->group_rb_trees[i];
        pthread_mutex_init(&base_rb_tree->mutex, NULL);
        base_rb_tree->isUsed = FALSE;
        base_rb_tree->t_index = rb_tree_group->offset + i;
        base_rb_tree->root.rb_node = NULL;
    }

    /* 有效红黑树数量赋值 */
    base_rb_tree_root.rb_trees_max_num += rb_tree_group->number;
    return BASE_RBTREE_NO_ERROR;
}

static inline int global_init_base_rbtrees()
{
    if(!isBaseRbtreeInitialized)
    {
        BASE_RBTREE_GROUP *rb_tree_group = NULL;
        int ret;

        /* 对红黑树组的数据结构进行初始化 */
        memset(&base_rb_tree_root, 0, sizeof(BASE_RBTREE_ROOT_DATA));
        base_rb_tree_root.rb_trees_max_num = 0;
        
        /* 对红黑树组0进行初始化 */
        rb_tree_group = (BASE_RBTREE_GROUP *)&base_rb_tree_root.rb_tree_group[0];
        ret = InitRbTreeGroup(rb_tree_group);
        if(ret != BASE_RBTREE_NO_ERROR)
            return ret;
        
        isBaseRbtreeInitialized = TRUE;
    }
    return BASE_RBTREE_NO_ERROR;
}

static inline int global_expand_base_rbtrees()
{
    BASE_RBTREE_GROUP *rb_tree_group = NULL;
    int old_group_num;
    
    /* 判断红黑树已有组数是不是已经超限 */
    old_group_num = base_rb_tree_root.rb_trees_max_num/BASE_RBTREE_NUM_PER_GROUP;
    if(old_group_num >= BASE_RBTREE_GROUP_MAX_NUM)
        return BASE_RBTREE_NO_ENOUGH_TREES;

    /* 增加一个新的红黑树组并进行初始化 */
    rb_tree_group = (BASE_RBTREE_GROUP *)&base_rb_tree_root.rb_tree_group[old_group_num];
    return InitRbTreeGroup(rb_tree_group);
}

/* 根据index,从所有红黑树组中获取对应的红黑树 */
static inline BASE_RBTREE_HEADER *BaseRbTree(int t_index)
{
    int g_index, g_offset, group_num;
    BASE_RBTREE_GROUP *rb_tree_group = NULL;

    group_num = base_rb_tree_root.rb_trees_max_num/BASE_RBTREE_NUM_PER_GROUP;
    g_index = t_index/BASE_RBTREE_NUM_PER_GROUP;
    if(g_index >= group_num)
        return NULL;

    g_offset = t_index % BASE_RBTREE_NUM_PER_GROUP;
    rb_tree_group = (BASE_RBTREE_GROUP *)&base_rb_tree_root.rb_tree_group[g_index];
    if(rb_tree_group->group_rb_trees == NULL)
        return NULL;
    
    return &rb_tree_group->group_rb_trees[g_offset];
}

/*
 *  创建红黑树
 *  参数:
 *      private_data_len - 红黑树数据字段(用户自定义)长度;
 *      t_index - 成功后返回的红黑树索引值;
 */
int CreateNewBaseRbTree(int private_data_len, int *t_index,
                        /*
                         *  match_func, 用户自定义比较方法， 参数:
                         *  1) 比较关键字key
                         *  2) 节点数据data
                         *  返回值: 1,0,-1, 表示大于,等于,小于
                         */
                        int (*match_func)(unsigned long, const char *),
                        /*
                         *  free_data_func, 用户自定义内存释放方法，在数据中有动态内存时才使用， 参数:
                         *  1) 节点数据data
                         *  返回值: 0-成功，否则失败
                         */
                        int (*free_data_func)(const char *),
                        /*
                         *  update_func, 用户自定义节点数据更新方法， 参数:
                         *  1) 比较关键字key
                         *  2) 用户自定义更新方法update_method
                         *  3) 用户自定义更新数据u_data
                         *  4) 节点数据data
                         *  返回值: 0-成功，否则失败
                         */
                        int (*update_func)(unsigned long, int, unsigned long, char *))
{
    int i, ret_v = BASE_RBTREE_NO_ERROR;
    int index = -1;
    BASE_RBTREE_HEADER *base_rb_tree = NULL;
    int current_rbtree_num;

    if(private_data_len < 0 || NULL == t_index || NULL == match_func)
        return BASE_RBTREE_INVALID_ARGUMENT;

    pthread_mutex_lock(&base_rbtree_global_mutex);

    ret_v = global_init_base_rbtrees();
    if(ret_v != BASE_RBTREE_NO_ERROR)
    {
        pthread_mutex_unlock(&base_rbtree_global_mutex);
        return ret_v;
    }

    current_rbtree_num = base_rb_tree_root.rb_trees_max_num;
    for(i=0; i<current_rbtree_num; i++)
    {
        base_rb_tree = BaseRbTree(i);
        if(NULL == base_rb_tree)
            break;
        
        if(!base_rb_tree->isUsed)
        {
            index = base_rb_tree->t_index;
            break;
        }
    }

    if(index < 0)
    {
        ret_v = global_expand_base_rbtrees();
        if(ret_v == BASE_RBTREE_NO_ERROR)
        {
            base_rb_tree = BaseRbTree(current_rbtree_num);
            if(base_rb_tree)
                index = base_rb_tree->t_index;
        }
    }

    if(index >= 0)
    {
        base_rb_tree->isUsed = TRUE;
        base_rb_tree->private_data_len = private_data_len;
        base_rb_tree->mem_alloc_failed = 0;
        base_rb_tree->node_num = 0;
        base_rb_tree->match_func = match_func;
        base_rb_tree->update_func = update_func;
        base_rb_tree->free_data_func = free_data_func;
    }
    
    pthread_mutex_unlock(&base_rbtree_global_mutex);

    *t_index = index;
    return ret_v;
}

static inline BASE_RBTREE_NODE *SearchBaseTree(BASE_RBTREE_HEADER *base_rb_tree, unsigned long key)
{
    struct rb_node *cur = NULL; // Current visiting node
    BASE_RBTREE_NODE*  cur_host;
    struct rb_root *root = &base_rb_tree->root;
    int ret;
    
    cur = root->rb_node;
    while( cur )
    {
        cur_host = rb_entry(cur, BASE_RBTREE_NODE, node);
        ret = base_rb_tree->match_func(key, cur_host->data);
        if (ret < 0)
            cur = cur->rb_left;
        else if (ret > 0)
            cur = cur->rb_right;
        else
            return cur_host;
    }
    
    return NULL;
}

/*
 *  向红黑树中插入一项新数据
 *  参数:
 *      t_index - 红黑树索引值;
 *      key - 比较关键字;
 *      data - 用户自定义节点数据，长度应为private_data_len, 且其中应包含key值;
 */
int InsertNewDataToBaseRbTree(int t_index, unsigned long key, char *data)
{
    struct rb_node **cur = NULL; // Current visiting node
    struct rb_node *parent = NULL;
    BASE_RBTREE_NODE*  cur_host;
    BASE_RBTREE_HEADER *base_rb_tree = NULL;
    struct rb_root *root;
    int ret, node_len;

    if( 0 == key || NULL == data || t_index < 0 ||
        t_index >= base_rb_tree_root.rb_trees_max_num )
    {
        return BASE_RBTREE_INVALID_ARGUMENT;
    }

    base_rb_tree = BaseRbTree(t_index);
    if(NULL == base_rb_tree)
        return BASE_RBTREE_INVALID_ARGUMENT;

    pthread_mutex_lock(&base_rb_tree->mutex);
    
    root = &base_rb_tree->root;
    cur = &(root->rb_node);
    while( *cur )
    {
        parent = *cur;
        cur_host = rb_entry(parent, BASE_RBTREE_NODE, node);
        ret = base_rb_tree->match_func(key, cur_host->data);
        if (ret < 0)
            cur = &((*cur)->rb_left);
        else if (ret > 0)
            cur = &((*cur)->rb_right);
        else
        {
            pthread_mutex_unlock(&base_rb_tree->mutex);
            return BASE_RBTREE_DUPLICATE_ENTRY;
        }
    }

    node_len = sizeof(BASE_RBTREE_NODE) + base_rb_tree->private_data_len;
    cur_host = (BASE_RBTREE_NODE *)FxMalloc(node_len);
    if(NULL == cur_host)
    {
        base_rb_tree->mem_alloc_failed ++;
        pthread_mutex_unlock(&base_rb_tree->mutex);
        return BASE_RBTREE_MEM_ALLOC_FAILED;
    }

    memset(cur_host, 0, node_len);
    memcpy(cur_host->data, data, base_rb_tree->private_data_len);
    base_rb_tree->node_num ++;
    
    /* Link the node to the parent */
    rb_link_node( &(cur_host->node), parent, cur );
    rb_insert_color( &(cur_host->node), root );

    pthread_mutex_unlock(&base_rb_tree->mutex);
    return BASE_RBTREE_NO_ERROR;
}

/*
 *  从红黑树中删除一项数据
 *  参数:
 *      t_index - 红黑树索引值;
 *      key - 比较关键字;
 */
int RemoveDataFromBaseRbTree(int t_index, unsigned long key)
{
    BASE_RBTREE_NODE*  cur_host = NULL;
    BASE_RBTREE_HEADER *base_rb_tree = NULL;
    struct rb_root *root;
    
    if(0 == key || t_index < 0 || t_index >= base_rb_tree_root.rb_trees_max_num)
        return BASE_RBTREE_INVALID_ARGUMENT;

    base_rb_tree = BaseRbTree(t_index);
    if(NULL == base_rb_tree)
        return BASE_RBTREE_INVALID_ARGUMENT;

    pthread_mutex_lock(&base_rb_tree->mutex);

    root = &base_rb_tree->root;
    cur_host = SearchBaseTree(base_rb_tree, key);
    if(cur_host)
    {
        rb_erase(&cur_host->node, root);
        base_rb_tree->node_num --;
        if(NULL != base_rb_tree->free_data_func)
            base_rb_tree->free_data_func(cur_host->data);
        FxFree(cur_host);
    }
    
    pthread_mutex_unlock(&base_rb_tree->mutex);

    return BASE_RBTREE_NO_ERROR;
}

/*
 *  更新红黑树节点数据
 *  参数:
 *      t_index - 红黑树索引值;
 *      key - 比较关键字;
 *      update_method - 用户自定义更新方法;
 *      u_data - 用户自定义更新数据;
 */
int UpdateDataOfBaseRbTree(int t_index, unsigned long key, int update_method, unsigned long u_data)
{
    BASE_RBTREE_NODE*  cur_host = NULL;
    BASE_RBTREE_HEADER *base_rb_tree = NULL;
    
    if(0 == key || t_index < 0 || t_index >= base_rb_tree_root.rb_trees_max_num)
        return BASE_RBTREE_INVALID_ARGUMENT;

    base_rb_tree = BaseRbTree(t_index);
    if(NULL == base_rb_tree)
        return BASE_RBTREE_INVALID_ARGUMENT;

    pthread_mutex_lock(&base_rb_tree->mutex);

    if(NULL == base_rb_tree->update_func)
    {
        pthread_mutex_unlock(&base_rb_tree->mutex);
        return BASE_RBTREE_NO_UPDATE_FUNC;
    }
    
    cur_host = SearchBaseTree(base_rb_tree, key);
    if(cur_host)
    {
        int ret = base_rb_tree->update_func(key, update_method, u_data, cur_host->data);
        pthread_mutex_unlock(&base_rb_tree->mutex);

        if(ret < 0)
            return BASE_RBTREE_INVALID_UPDATE_METHOD;
        else
            return BASE_RBTREE_NO_ERROR;
    }
    else
    {
        pthread_mutex_unlock(&base_rb_tree->mutex);
        return BASE_RBTREE_NO_DATA_MATCHED;
    }
}

/*
 *  遍历红黑树节点
 *  参数:
 *      t_index - 红黑树索引值;
 *      private_key - 回调关键字;
 *      traverse_callback - 用户自定义回调函数,参数:
 *      1) 回调关键字private_key
 *      2) 用户自定义节点数据data
 *      3) 返回值不等于0，则自动删除该节点
 */
int BaseRbTreeTraversal(int t_index, unsigned long private_key,
                        int (*traverse_callback)(unsigned long, const char *))
{
    BASE_RBTREE_HEADER *base_rb_tree = NULL;
    struct rb_root *root;
    struct rb_node *cur = NULL;
    struct rb_node *next = NULL;
    BASE_RBTREE_NODE *cur_host = NULL;
    int ret;
    
    if(t_index < 0 || t_index >= base_rb_tree_root.rb_trees_max_num || NULL == traverse_callback)
        return BASE_RBTREE_INVALID_ARGUMENT;

    base_rb_tree = BaseRbTree(t_index);
    if(NULL == base_rb_tree)
        return BASE_RBTREE_INVALID_ARGUMENT;

    pthread_mutex_lock(&base_rb_tree->mutex);

    root = &base_rb_tree->root;
    cur = rb_first(root);
    while(cur)
    {
        next = rb_next(cur);
        cur_host = rb_entry(cur, BASE_RBTREE_NODE, node);
        ret = traverse_callback(private_key, cur_host->data);
        if(ret != 0)
        {
            rb_erase(cur, root);
            base_rb_tree->node_num --;
            if(NULL != base_rb_tree->free_data_func)
                base_rb_tree->free_data_func(cur_host->data);
            FxFree(cur_host);
        }

        cur = next;
    }
    
    pthread_mutex_unlock(&base_rb_tree->mutex);
    return BASE_RBTREE_NO_ERROR;
}

/*
 *  查找红黑树节点
 *  参数:
 *      t_index - 红黑树索引值;
 *      key - 比较关键字;
 */
int GetDataFromBaseRbTree(int t_index, unsigned long key, char **data)
{
    BASE_RBTREE_NODE*  cur_host = NULL;
    BASE_RBTREE_HEADER *base_rb_tree = NULL;
    int ret_v = BASE_RBTREE_NO_ERROR;
    
    if(0 == key || t_index < 0 || t_index >= base_rb_tree_root.rb_trees_max_num || NULL == data)
        return BASE_RBTREE_INVALID_ARGUMENT;

    base_rb_tree = BaseRbTree(t_index);
    if(NULL == base_rb_tree)
        return BASE_RBTREE_INVALID_ARGUMENT;

    pthread_mutex_lock(&base_rb_tree->mutex);

    cur_host = SearchBaseTree(base_rb_tree, key);
    if(cur_host)
    {
        *data = (char *)FxMalloc(base_rb_tree->private_data_len);
        if (NULL == *data)
        {
            base_rb_tree->mem_alloc_failed ++;
            ret_v = BASE_RBTREE_MEM_ALLOC_FAILED;
        }
        else
        {
            memcpy(*data, cur_host->data, base_rb_tree->private_data_len);
        }
    }
    else
    {
        ret_v = BASE_RBTREE_NO_DATA_MATCHED;
    }
    pthread_mutex_unlock(&base_rb_tree->mutex);

    return ret_v;
}


static inline int FreeAllRbTreeNodes(BASE_RBTREE_HEADER *base_rb_tree)
{
    struct rb_root *root;
    struct rb_node *cur = NULL;
    struct rb_node *next = NULL;
    BASE_RBTREE_NODE *cur_host = NULL;
    
    pthread_mutex_lock(&base_rb_tree->mutex);

    root = &base_rb_tree->root;
    cur = rb_first(root);
    while(cur)
    {
        next = rb_next(cur);

        cur_host = rb_entry(cur, BASE_RBTREE_NODE, node);
        rb_erase(cur, root);
        base_rb_tree->node_num --;
        if(NULL != base_rb_tree->free_data_func)
            base_rb_tree->free_data_func(cur_host->data);
        FxFree(cur_host);

        cur = next;
    }
    
    pthread_mutex_unlock(&base_rb_tree->mutex);
    return BASE_RBTREE_NO_ERROR;
}

/*
 * 解使用红黑树
 * 参数:
 *     t_index - 红黑树索引值
 */
int BaseRbTreeRelease(int t_index)
{
    BASE_RBTREE_HEADER *base_rb_tree = NULL;

    if(t_index < 0 || t_index >= base_rb_tree_root.rb_trees_max_num)
    {
        return BASE_RBTREE_INVALID_ARGUMENT;
    }

    base_rb_tree = BaseRbTree(t_index);
    if(NULL == base_rb_tree)
        return BASE_RBTREE_INVALID_ARGUMENT;
    
    FreeAllRbTreeNodes(base_rb_tree);

    pthread_mutex_lock(&base_rbtree_global_mutex);

    base_rb_tree->isUsed = FALSE;
    base_rb_tree->private_data_len = 0;
    base_rb_tree->mem_alloc_failed = 0;
    base_rb_tree->node_num = 0;
    base_rb_tree->match_func = NULL;
    base_rb_tree->update_func = NULL;
    base_rb_tree->free_data_func = NULL;

    pthread_mutex_unlock(&base_rbtree_global_mutex);
    return BASE_RBTREE_NO_ERROR;
}

