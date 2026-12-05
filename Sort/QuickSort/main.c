#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <print.h>

void swap(int *arr, int low, int high) {
	int t = arr[low];
	arr[low] = arr[high];
	arr[high] = t;
}

int partition1(int *arr, int low, int high) {
	int base = arr[high];
	int i = low - 1;
	for (int j = low; j < high; ++j) {
		if (arr[j] <= base) {
			++i;
			swap(arr, i, j);
		}
	}
	swap(arr, i + 1, high);
	return i + 1;
}

void quickSort1(int *arr, int low, int high) {
	if (low >= high) {
		return;
	}
	int base = partition1(arr, low, high);
	if (low < base) {
		quickSort1(arr, low, base - 1);
	}
	if (high > base) {
		quickSort1(arr, base + 1, high);
	}
}

int partition2(int *arr, int low, int high) {
	int base = arr[low];
	int i = low - 1;
	int j = high + 1;

	while (i < j) {
		do {
			++i;
		} while(i <= high && arr[i] < base);

		do {
			--j;
		} while(j >= low && arr[j] > base);
		if (i < j) {
			swap(arr, i, j);
		}
	}

	return j;
}

void quickSort2(int *arr, int low, int high) {
	if (low >= high) {
		return;
	}
	int base = partition2(arr, low, high);
	if (low < base) {
		quickSort2(arr, low, base);
	}
	if (high > base + 1) {
		quickSort2(arr, base + 1, high);
	}
}

int main(int argc, char **argv) {
	if (argc <= 1) {
		printf("Usage: ./main 5 1 2 3 9 8 4\n");
		return -1;
	}

	int *arr1 = calloc(argc - 1, sizeof(int));
	if (arr1 == NULL) {
		printf("Failed to calloc arr1\n");
		return -1;
	}

	int *arr2 = calloc(argc - 1, sizeof(int));
	if (arr2 == NULL) {
		printf("Failed to calloc arr2\n");
		return -1;
	}

	for (int idx = 0; idx < argc - 1; ++idx) {
		arr1[idx] = atoi(argv[idx + 1]);
		arr2[idx] = atoi(argv[idx + 1]);
	}

	PrintInts(arr1, argc - 1);

	//partition(arr, 0, argc - 2);
	quickSort1(arr1, 0, argc - 2);

	printf("arr1:\n");
	PrintInts(arr1, argc - 1);

	quickSort2(arr2, 0, argc - 2);
	printf("arr2:\n");
	PrintInts(arr2, argc - 1);
	return 0;
}


