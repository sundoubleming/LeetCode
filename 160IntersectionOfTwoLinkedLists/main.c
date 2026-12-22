#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "list.h"

struct ListNode *getIntersectionNode(struct ListNode *headA, struct ListNode *headB) {
	if (headA == NULL || headB == NULL) {
		return NULL;
	}

	struct ListNode *pa = headA;
	struct ListNode *pb = headB;
	bool a2b = false;
	bool b2a = false;
	while (pa != pb) {
		//pa = pa->next ? pa->next : headB;
		//pb = pb->next ? pb->next : headA;
		if (pa->next) {
			pa = pa->next;
		} else if (a2b == false) {
			pa = headB;
			a2b = true;
		} else {
			pa = NULL;
		}
		if (pb->next) {
			pb = pb->next;
		} else if (b2a == false) {
			pb = headA;
			b2a = true;
		} else {
			pb = NULL;
		}
	}

	if (pa == pb) {
		return pa;
	} else {
		return NULL;
	}
}

int main(int argc, char **argv) {
	if (argc < 3) {
		printf("Usage: ./main 1 1 1 2 2 3\n");
		printf("\targv[1] => skipA\n");
		printf("\targv[2] => skipB\n");
		printf("\targv[3: 3 + skipA) => ListA Befor The Intersected Node\n");
		printf("\targv[3 + skipA + 1: 3 + skipA + 1 + skipB) => ListB Befor The Intersected Node\n");
		printf("\targv[3 + skipA + skipB:) => The Intersection Nodes\n");
		return -1;
	}

	int skipA = atoi(argv[1]);
	int skipB = atoi(argv[2]);
	int intersections = argc - skipA - skipB - 3;
	int sizeA = skipA + intersections;
	int sizeB = skipB + intersections;

	int *arrA = calloc(skipA, sizeof(int));
	int *arrB = calloc(skipB, sizeof(int));
	int *arrC = calloc(intersections, sizeof(int));
	if (arrA == NULL || arrB == NULL || arrC == NULL) {
		printf("Failed to calloc\n");
		return -1;
	}

	for (int idx = 0; idx < skipA; ++idx) {
		arrA[idx] = atoi(argv[idx + 3]);
	}
	for (int idx = 0; idx < skipB; ++idx) {
		arrB[idx] = atoi(argv[idx + 3 + skipA]);
	}
	for (int idx = 0; idx < intersections; ++idx) {
		arrC[idx] = atoi(argv[idx + 3 + skipA + skipB]);
	}

	struct ListNode *listA = newList(skipA, arrA);
	struct ListNode *listB = newList(skipB, arrB);
	struct ListNode *listC = newList(intersections, arrC);

	printf("ListA: ");
	printList(listA);
	printf("ListB: ");
	printList(listB);
	printf("ListC: ");
	printList(listC);
	struct ListNode *idx = listA;
	while(idx && idx->next) {
		idx = idx->next;
	}
	idx->next = listC;
	idx = listB;
	while(idx && idx->next) {
		idx = idx->next;
	}
	idx->next = listC;
	struct ListNode *p = getIntersectionNode(listA, listB);
	if ( p != NULL) {
		printf("Intersection Of ListA/ListB: %d\n", p->val);
	} else {
		printf("None Intersection Of ListA/ListB\n");
	}
	return 0;
}

