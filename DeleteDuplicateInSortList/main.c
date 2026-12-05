#include <stdio.h>
#include <stdlib.h>
#include "list.h"

struct ListNode *DeleteDuplicateInSortList1(struct ListNode *list) {
	if (list == NULL) {
		return list;
	}

	struct ListNode h;
	h.next = list;

	struct ListNode *idx = list;
	struct ListNode *pre = &h;

	bool jump = false;
	while (idx->next) {
		if (idx->next->val == idx->val) {
			jump = true;
			idx = idx->next;
		} else {
			if (jump) {
				pre->next = idx->next;
				idx = pre->next;
			} else {
				pre = idx;
				idx = idx->next;
			}
			jump = false;
		}
	}
	if (jump) {
		pre->next = NULL;
	}

	return h.next;
}

int main(int argc, char **argv) {
	if (argc <= 1) {
		printf("Usage: ./main 1 2 3 3 4 4 5\n");
		return 0;
	}

	int *arr = calloc(argc - 1, sizeof(int));
	if (arr == NULL) {
		printf("Failed to calloc");
		return -1;
	}
	for (int idx = 0; idx < argc - 1; ++idx) {
		arr[idx] = atoi(argv[idx + 1]);
	}

	struct ListNode *l = newList(argc - 1, arr);
	printf("List: \n\t");
	printList(l);
	struct ListNode *l1 = DeleteDuplicateInSortList1(l);
	printf("List1: \n\t");
	printList(l1);
	return 0;
}
