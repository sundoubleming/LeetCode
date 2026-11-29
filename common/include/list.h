#ifndef LIST_H
#define LIST_H
#include <inttypes.h>
#include <stdbool.h>

struct ListNode {
   int val;
   struct ListNode *next;
};

/**
 * @brief 创建新的ListNode节点
 * @param  val node节点的val值
 * @return struct TreeNode* 新建的节点指针
 */
struct ListNode *newListNode(int val);

/**
 * @brief 创建新的list
 * @param  argc               同main函数
 * @param  argv               同main函数
 * @return struct ListNode *  链表
 */
struct ListNode *newList(int argc, int *argv);

/**
 * @brief 释放list
 * @param  head             list
 */
void freeList(struct ListNode *head);

/**
 * @brief 打印list
 * @param  head             list
 */
void printList(struct ListNode *head);

/**
 * @brief 找链表list的中间节点
 * @param  head             链表头指针
 * @return struct ListNode* 中间节点指针
 */
struct ListNode *findListMid(struct ListNode *head);

/**
 * @brief 反转链表
 * @param  head             链表头
 */
struct ListNode *reverseList(struct ListNode *head);


// 队列
struct Queue {
	uint32_t size;
	struct ListNode *head;	// 头，空
	struct ListNode *tail;	// 尾
};

/**
 * @brief 判断一个队列是否有效
 * @param q	队列
 * @return 是否有效
 */
bool ValidQueue(struct Queue *q);

/**
 * @brief 创建一个队列
 * @return 队列
 */
struct Queue *NewQueue();

/**
 *	@brief 释放一个队列
 *	@param q	要释放的队列
 */
void FreeQueue(struct Queue *q);

/**
 * @brief 插入一个新节点
 * @param q		要插入的队列
 * @param node	要插入的节点，在压出之前，内存由q管理
 */
void PushIntoQueue(struct Queue *q, struct ListNode *node);

/**
 * @brief 压出队列的第一个节点
 * @param q		要压出的队列
 * @return		压出的节点，调用者需要free
 */
struct ListNode *PopFromQueue(struct Queue *q);

/**
 * @brief 获取队列下一个被压出的节点，调用者不能free
 * @param q		队列
 * @return		节点
 */
struct ListNode *QueueTail(struct Queue *q);

#endif
