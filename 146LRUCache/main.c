#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "stringCommon.h"

struct HashNode {
	int				key;
	int				val;
	struct HashNode *next;
	struct HashNode *pre;
	struct HashNode *lruNext;
	struct HashNode *lruPre;
};

typedef struct {
	int				size;
	int				cap;
	struct HashNode hash[3000];
	struct HashNode lruHead;
	struct HashNode *lruTail;
} LRUCache;

LRUCache* lRUCacheCreate(int capacity) {
	LRUCache *obj = calloc(1, sizeof(LRUCache));
	obj->cap = capacity;
	return obj;
}

void lRUReplaceHot(LRUCache* obj, struct HashNode* node) {
	if (obj->lruTail == node) {
		obj->lruTail = node->lruPre;
		if (obj->lruTail == &(obj->lruHead)) {
			obj->lruTail = NULL;
		}
	}
	//	先从lru中摘掉
	node->lruPre->lruNext = node->lruNext;
	if (node->lruNext) {
		node->lruNext->lruPre = node->lruPre;
	}
	// 插入lru头
	node->lruPre = &(obj->lruHead);
	node->lruNext = obj->lruHead.lruNext;

	obj->lruHead.lruNext->lruPre = node;
	obj->lruHead.lruNext = node;
	return;
}

void lRUNewHot(LRUCache* obj, struct HashNode *node) {
	// 插入lru链头
	if (obj->lruHead.lruNext) {
		node->lruPre = &(obj->lruHead);
		node->lruNext = obj->lruHead.lruNext;

		obj->lruHead.lruNext->lruPre = node;
		obj->lruHead.lruNext = node;
	} else {
		// 第一个节点
		obj->lruHead.lruNext = node;
		node->lruPre = &(obj->lruHead);
		node->lruNext = NULL;
		obj->lruTail = node;
	}
	
}

int lRUCacheGet(LRUCache* obj, int key) {
	int hkey = key % 3000;
	struct HashNode *idx = &(obj->hash[hkey]);
	while (idx->next && idx->next->key != key) {
		idx = idx->next;
	}

	if (idx->next && idx->next->key == key) {
		int ret = idx->next->val;
		struct HashNode *node = idx->next;
		
		lRUReplaceHot(obj, node);
		return ret;
	} else {
		return -1;
	}
}

void lRUCachePut(LRUCache* obj, int key, int value) {
	int hkey = key % 3000;
	struct HashNode *node = NULL;
	struct HashNode *idx = &(obj->hash[hkey]);
	while(idx->next && idx->next->key != key) {
		idx = idx->next;
	}

	int newFlag = 0;
	if (idx->next) {
		idx->next->val = value;
		node = idx->next;
		// 从lru链移除
		// node->lruPre->lruNext = node->lruNext;
		// node->lruNext->lruPre = node->lruPre;
		lRUReplaceHot(obj, node);
		return;
	}
	
	node = calloc(1, sizeof(struct HashNode));
	// 假设不会失败
	node->key = key;
	node->val = value;
	node->next = NULL;
	node->pre = idx;
	idx->next = node;

	lRUNewHot(obj, node);
	if (obj->size == obj->cap) {
		obj->lruTail = obj->lruTail->lruPre;
		struct HashNode *tmp = obj->lruTail->lruNext;
		tmp->pre->next = tmp->next;
		if (tmp->next) {tmp->next->pre = tmp->pre;}
		free(tmp);
		obj->lruTail->lruNext = NULL;
	} else {
		++obj->size;
	}
	return;
}

void lRUCacheFree(LRUCache* obj) {
	for (int idx = 0; idx < 3000; ++idx) {
		struct HashNode *tmp = obj->hash[idx].next;
		while(tmp) {
			struct HashNode *next = tmp->next;
			free(tmp);
			tmp = next;
		}
	}

	return;
}

/**
 * Your LRUCache struct will be instantiated and called as such:
 * LRUCache* obj = lRUCacheCreate(capacity);
 * int param_1 = lRUCacheGet(obj, key);
 
 * lRUCachePut(obj, key, value);
 
 * lRUCacheFree(obj);
*/

enum OP {
	PUT,
	GET,
	END,
};

static enum OP getOp(char *buff, int *key, int *val) {
	char del = ' ';
	u_int32_t size = 0;
	char **ops = splitString(buff, strlen(buff), del, &size);
	if (ops != NULL) {
		if (strncmp(ops[0], "get", 3) == 0 && size == 2) {
			*key = atoi(ops[1]);
			return GET;
		} else if (strncmp(ops[0], "put", 3) == 0 && size == 3) {
			*key = atoi(ops[1]);
			*val = atoi(ops[2]);
			return PUT;
		} else {
			return END;
		}
	}

	return END;
}

int main(int argc, char **argv) {
	if (argc != 2) {
		printf("Usage: ./main 10\n");
		return -1;
	}

	int cap = atoi(argv[1]);
	LRUCache *obj = lRUCacheCreate(cap);
	char buff[64] = {0};
	int endF = 0;
	for (;;) {
		if (endF) {
			break;
		}
		if (fgets(buff, 64, stdin) == NULL) {
			printf("Failed to fgets, err: %d(%s)\n", errno, strerror(errno));
			return -1;
		} else {
			int key, val;
			switch (getOp(buff, &key, &val)) {
				case PUT:
					lRUCachePut(obj, key, val);
					break;
				case GET:
					printf("Get(%d): %d\n", key, lRUCacheGet(obj, key));
					break;
				case END:
					endF = 1;
					break;
			}
		}
	}

	lRUCacheFree(obj);
	return 0;
}
