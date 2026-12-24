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
	int htable[128] = {0};
	hash(t, strlen(t), htable);
	int exists[128];

	struct Queue *idxq = NewQueue();
	int32_t start = -1;
	int32_t end = -1;
	uint32_t remain = strlen(t);

	int32_t min_s = start;
	int32_t min_e = strlen(s) - 1;

	for (int idx = 0; idx < strlen(s); ++idx) {
		// 不在子串里
		if (htable[s[idx]] == 0) {
			continue;
		}
		
		// 先加入idxq
		if (start == -1) {
			start = idx;
		}
		end = idx;
		PushIntoQueue(idxq, newListNode(idx));		
		
		int val = s[idx];
		
		if (htable[val] > exists[val]) {
			++exists[val];
			--remain;
		} else {
			++exists[val];
			struct ListNode *tail = QueueTail(idxq);
			// 最左侧的值已经多了
			while (tail && htable[s[tail->val]] < exists[s[tail->val]]) {
				--exists[s[tail->val]];
				// 右移左边界
				PopFromQueue(idxq);
				tail = QueueTail(idxq);
				start = tail->val;
			}
		}

		if (remain == 0 && (end - start + 1) < (min_e - min_s + 1)) {
			min_s = start;
			min_e = end;
		}

	}

	FreeQueue(idxq);
	if (min_s == -1 || min_e == -1) {
		return "";
	}  else {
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
