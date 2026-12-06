#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "print.h"

void swap(int *arr, int i, int j) {
	int t = arr[i];
	arr[i] = arr[j];
	arr[j] = t;
}

void BubbleSort(int *arr, int len) {
	if (arr == NULL) {
		return;
	}

	for (int i = len - 1; i >= 0; --i) {
		for (int j = 0; j < i; ++j) {
			if (arr[j] > arr[i]) {
				swap(arr, i, j);
			}
		}
	}
}

int main(int argc, char **argv) {
	if (argc <= 1) {
		printf("Usage: ./main 5 2 4 1 9 7 8 0\n");
		return -1;
	}

	int *arr = calloc(argc - 1, sizeof(int));
	for (int idx = 0; idx < argc - 1; ++idx) {
		arr[idx] = atoi(argv[idx + 1]);
	}

	printf("Origin Array:\n");
	PrintInts(arr, argc - 1);

	BubbleSort(arr, argc - 1);

	printf("After BubbleSort: \n");
	PrintInts(arr, argc - 1);
	return 0;
}
