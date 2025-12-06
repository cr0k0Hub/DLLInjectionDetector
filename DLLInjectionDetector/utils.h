#pragma once
#include <stdio.h>
#include <windows.h>

typedef struct {
	DWORD* pdwData;
	size_t cbSize;
	size_t cbCapacity;
} DLLarray;

void init_array(DLLarray* arr) {
	arr->pdwData = (DWORD*)malloc(sizeof(DWORD));
	arr->cbSize = 0;
	arr->cbCapacity = 1;
}

void free_array(DLLarray* arr) {
	free(arr->pdwData);
	arr->pdwData = NULL;
	arr->cbSize = 0;
	arr->cbCapacity = 0;
}

BOOL array_contains(DLLarray* arr, DWORD dwModuleID) {
	for (size_t i = 0; i < arr->cbSize; i++) {
		if (arr->pdwData[i] == dwModuleID) {
			return TRUE;
		}
	}

	return FALSE;
}

void append(DLLarray* arr, DWORD dwValue) {
	if (arr->cbSize + 1 >= arr->cbCapacity) {
		size_t newCapacity = (arr->cbCapacity == 0) ? 1 : arr->cbCapacity * 2;

		DWORD* tmpData = (DWORD*)realloc(arr->pdwData, newCapacity * sizeof(DWORD));
		if (tmpData == NULL) {
			printf("[-] memory allocation failed. Error: %ld\n", GetLastError());
			return;
		}

		arr->pdwData = tmpData;
		arr->cbCapacity = newCapacity;
	}

	arr->pdwData[arr->cbSize++] = dwValue;
}