#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

struct queue_t {
	int		arr1[16];
	int		arr2[16];
	int		top1;		// 初始值为-1
	int		top2;		// 初始值为-1
};

int Push(struct queue_t *q, int x) {
	// stack1 满,往stack2推
	if (q->top1 == 15) {
		int arr2_rest = 15 - q->top2;
		for (int idx = 0; idx < arr2_rest; ++idx) {
			q->arr2[++q->top2] = q->arr1[q->top1 - idx];
		}
		q->top1 -= arr2_rest;
	}

	// stack2也是满的，整个队列都是满的了
	if (q->top1 == 15) {
		return -1;
	}

	q->arr1[++q->top1] = x;
	return 0;
}

int Pop(struct queue_t *q, int *x) {
	// stack2 有值，先从stack2拿值
	if (q->top2 != -1) {
		*x = q->arr2[q->top2--];
		return 0;
	}

	// stack2 没值，把stack1全部推到stack2
	for (int idx = q->top1; idx >= 0; --idx) {
		q->arr2[++q->top2] = q->arr1[idx];
	}
	q->top1 = -1;
	if (q->top2 == -1) {
		return -1;
	} else {
		*x = q->arr2[q->top2--];
		return 0;
	}
}

struct queue_t *NewQueue() {
	struct queue_t *q = calloc(1, sizeof(struct queue_t));
	if (q == NULL) {
		return NULL;
	} else {
		q->top1 = -1;
		q->top2 = -1;
		return q;
	}
}

void FreeQueue(struct queue_t *q) {
	free(q);
}

int main(int argc, char **argv) {
	if (argc == 1) {
		printf("Uasge: ./main 1 2 3 4\n");
		return -1;
	}

	int *xs = calloc(argc - 1, sizeof(int));
	for (int idx = 0; idx < argc - 1; ++idx) {
		xs[idx] = atoi(argv[idx + 1]);
	}

	struct queue_t *q = NewQueue();
	if (q == NULL) {
		printf("Failed to NewQueue, err: %d(%s)", errno, strerror(errno));
		return -1;
	}

	for (int idx = 0; idx < argc - 1; ++idx) {
		if (-1 == Push(q, xs[idx])) {
			int x;
			if (-1 == Pop(q, &x)) {
				printf("Failed to Pop()\n");
			} else {
				printf("%d ", x);
			}
		}
	}

	int x;
	while (-1 != Pop(q, &x)) {
		printf("%d ", x);
	}
	return 0;
}



