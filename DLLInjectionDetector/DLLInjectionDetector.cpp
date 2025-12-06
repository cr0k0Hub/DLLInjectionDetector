#include "utils.h"
#include <tlhelp32.h>

BOOL isProcessExist(DWORD PID) {
	HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, PID);
	if (hProcess) {
		CloseHandle(hProcess);
		return TRUE;
	}

	printf("[!] OpenProcess failed with error: %ld\n", GetLastError());
	return FALSE;
}

BOOL getDLLs(DLLarray* arr, DWORD PID) {
	MODULEENTRY32 ME;
	ZeroMemory(&ME, sizeof(MODULEENTRY32));
	ME.dwSize = sizeof(MODULEENTRY32);

	if (!isProcessExist(PID)) {
		printf("[-] process with PID <%ld> does not exist\n", PID);
		return FALSE;
	}

	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, PID);
	if (hSnapshot == INVALID_HANDLE_VALUE) {
		printf("[-] CreateToolhelp32Snapshot failed. Error: %ld\n", GetLastError());
		return FALSE;
	}

	if (!Module32First(hSnapshot, &ME)) {
		printf("Module32First failed. Error: %ld\n", GetLastError());
		goto _CLEANUP;
	}

	do {
		//wprintf(L"\t_[%s] [%s]\n", ME.szModule, ME.szExePath);
		append(arr, ME.th32ModuleID);
	} while (Module32Next(hSnapshot, &ME));

_CLEANUP:
	if (hSnapshot) {
		CloseHandle(hSnapshot);
	}
	hSnapshot = NULL;

	ZeroMemory(&ME, sizeof(MODULEENTRY32));

	return TRUE;
}

int main() {
	wprintf(L"----------[DLL INJECTION DETECTOR STARTED]----------\n\n");

	wprintf(L"Input PID: ");
	DWORD PID;
	scanf_s("%d", &PID);

	if (!isProcessExist(PID)) {
		wprintf(L"Process with PID %ld does not exist\n", PID);
		return EXIT_FAILURE;
	}

	SYSTEMTIME   lt;
	DLLarray oldDLLs;
	DLLarray newDLLs;

	init_array(&oldDLLs);
	getDLLs(&oldDLLs, PID);

	while (1) {
		init_array(&newDLLs);
		getDLLs(&newDLLs, PID);

		for (size_t i = 0; i < newDLLs.cbSize; i++) {
			DWORD dwModuleID = newDLLs.pdwData[i];
			if (!array_contains(&oldDLLs, dwModuleID)) {
				GetLocalTime(&lt);

				wprintf(L"\t%02d:%02d:%02d [FOUND NEW DLL] %d\n", 
					lt.wHour, 
					lt.wMinute,
					lt.wSecond, 
					dwModuleID
				);

				
			}
		}

		free_array(&oldDLLs);
		//oldPIDs = newPIDs;
		oldDLLs.pdwData = newDLLs.pdwData;
		oldDLLs.cbSize = newDLLs.cbSize;
		oldDLLs.cbCapacity = newDLLs.cbCapacity;

		newDLLs.pdwData = NULL;
		newDLLs.cbSize = 0;
		newDLLs.cbCapacity = 0;
	}

	free_array(&oldDLLs);
	oldDLLs.pdwData = newDLLs.pdwData;
	oldDLLs.cbSize = newDLLs.cbSize;
	oldDLLs.cbCapacity = newDLLs.cbCapacity;

	free_array(&newDLLs);
	newDLLs.pdwData = NULL;
	newDLLs.cbSize = 0;
	newDLLs.cbCapacity = 0;

	return EXIT_SUCCESS;
}