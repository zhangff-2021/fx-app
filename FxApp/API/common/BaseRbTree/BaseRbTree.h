/*
 *  BaseRbTree.h
 */

#ifndef __BASE_RB_TREE_H__
#define __BASE_RB_TREE_H__

#include "rbtree.h"

#ifndef BOOL
#define BOOL int
#endif

#ifndef TRUE
#define TRUE    1
#endif

#ifndef FALSE
#define FALSE   0
#endif

#define BASE_RBTREE_INITIAL_NUM     4
#define BASE_RBTREE_INCREASE_NUM    4

enum
{
    BASE_RBTREE_NO_ERROR = 0,
    BASE_RBTREE_INVALID_ARGUMENT,
    BASE_RBTREE_NO_ENOUGH_TREES,
    BASE_RBTREE_DUPLICATE_ENTRY,
    BASE_RBTREE_MEM_ALLOC_FAILED,
    BASE_RBTREE_NO_UPDATE_FUNC,
    BASE_RBTREE_NO_DATA_MATCHED,
    BASE_RBTREE_INVALID_UPDATE_METHOD,

    
    BASE_RBTREE_MAX_RETURN_VALUE,
};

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
                        int (*update_func)(unsigned long, int, unsigned long, char *));

/*
 *  向红黑树中插入一项新数据
 *  参数:
 *      t_index - 红黑树索引值;
 *      key - 比较关键字;
 *      data - 用户自定义节点数据，长度应为private_data_len, 且其中应包含key值;
 */
int InsertNewDataToBaseRbTree(int t_index, unsigned long key, char *data);

/*
 *  从红黑树中删除一项数据
 *  参数:
 *      t_index - 红黑树索引值;
 *      key - 比较关键字;
 */
int RemoveDataFromBaseRbTree(int t_index, unsigned long key);

/*
 *  更新红黑树节点数据
 *  参数:
 *      t_index - 红黑树索引值;
 *      key - 比较关键字;
 *      update_method - 用户自定义更新方法;
 *      u_data - 用户自定义更新数据;
 */
int UpdateDataOfBaseRbTree(int t_index, unsigned long key, int update_method, unsigned long u_data);

/*
 *  遍历红黑树节点
 *  参数:
 *      t_index - 红黑树索引值;
 *      private_key - 回调关键字;
 *      traverse_callback - 用户自定义回调函数,参数:
 *      1) 回调关键字private_key
 *      2) 用户自定义节点数据data
 */
int BaseRbTreeTraversal(int t_index, unsigned long private_key,
                        int (*traverse_callback)(unsigned long, const char *));

/*
 * 解使用红黑树
 * 参数:
 *     t_index - 红黑树索引值
 */
int BaseRbTreeRelease(int t_index);

#endif
