#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "list.h"

int main(int argc, char **argv) {
	if (argc < 3) {
		printf("Usage: ./main 3 3 1 2 3 2 2 3\n");
		return -1;
	}

	int sizeA = atoi(argv[1]);
	int *argvA = calloc(sizeA, sizeof(int));
	if (argvA == NULL) {
		printf("Failed to calloc\n");
		return -1;
	}
	for (int idx = 0; idx < sizeA; ++idx) {
		argvA[idx] = atoi(argv[idx + 3]);
	}
	struct ListNode *listA = newList(sizeA, argvA);
	if (listA == NULL) {
		printf("Failed to newList(%d)", sizeA);
		return -1;
	}

	int sizeB = atoi(argv[2]);
	int *argvB = calloc(sizeB, sizeof(int));
	if (argvB == NULL) {
		printf("Failed to calloc\n");
		return -1;
	}
	for (int idx = 0; idx < sizeB; ++idx) {
		argvB[idx] = atoi(argv[idx + 3 + sizeA]);
	}
	struct ListNode *listB = newList(sizeB, argvB);
	if (listB == NULL) {
		printf("Failed to newList(%d)", sizeB);
		return -1;
	}

	printList(listA);
	printList(listB);
	return 0;
}

