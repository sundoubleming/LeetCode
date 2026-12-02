#include <stdio.h>
#include <string.h>
#include "list.h"

void hash(char *str, size_t len, int htable[128]) {
	for (int idx = 0; idx < len; ++idx) {
		htable[str[idx]] = htable[str[idx]] + 1;
	}
	return;
}

char* minWindow(char* s, char* t) {
	int htable[128];
	hash(t, strlen(t), htable);
	int exists[128];

	struct Queue *idxq = NewQueue();
	uint32_t start = -1;
	uint32_t end = -1;
	uint32_t remain = strlen(t);

	uint32_t min_s = start;
	uint32_t min_e = end;

	for (int idx = 0; idx < strlen(s); ++idx) {
		// 不在子串里
		if (htable[s[idx]] == 0) {
			continue;
		} else if (htable[s[idx]] - exists[s[idx]] > 0) {
			// 还有缺，当前需要加入
			if (start == -1) start = idx;
			// 右移end
			end = idx;
			--remain;
			PushIntoQueue(idxq, newListNode(idx));
			exists[s[idx]] = exists[s[idx]] + 1;
			if (remain == 0) {
				min_s = start;
				min_e = end;
			}
		// 这里是s[idx]已经多了
		} else {
			end = idx;
			exists[s[idx]] = exists[s[idx]] + 1;
			struct ListNode *tmp = QueueTail(idxq);
			// 处理可以右移start的情况
			// 只要最新加入的元素和最开始的一样
			/*if (tmp != NULL && s[tmp->val] == s[idx]) {
				PopFromQueue(idxq);
				tmp = QueueTail(idxq);
			
			}*/
			while (tmp != NULL && exists[s[tmp->val]] > htable[s[tmp->val]]) {
				PopFromQueue(idxq);

				exists[s[tmp->val]] = exists[s[tmp->val]] - 1;
				tmp = QueueTail(idxq);
				start = tmp->val;
				min_s = start;
				min_e = end;
			}
		}
	}

	if (min_s == -1 || min_e == -1) {
		return NULL;
	} else if (min_e == strlen(s)) {
		return s + min_s;
	} else {
		s[min_e + 1] = '\0';
		return s + min_s;
	}
}

int main(int argc, char **argv) {
	if (argc != 3 || argv[1] == NULL || argv[2] == NULL) {
		printf("Usage: ./main ABCDEFG ABC");
		return -1;
	}

	printf("minWindow(%s, %s): \n%s\n", argv[1], argv[2], minWindow(argv[1], argv[2]));
	return 0;
}
