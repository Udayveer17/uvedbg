#include <stdio.h>
#include <Windows.h>




BOOL DebugLoop() {

	DEBUG_EVENT debug_event = { 0 };

	while (1) {

		if (!WaitForDebugEventEx(&debug_event, INFINITE)) {
			printf("[!] WaitForDebugEventEx Failed with the error code %d \n", GetLastError());
			break;
		}

		switch (debug_event.dwDebugEventCode) {
		case EXCEPTION_DEBUG_EVENT:
			printf("Exception\n");
			break;

		case CREATE_THREAD_DEBUG_EVENT:
			printf("CreateThread\n");
			break;

		case CREATE_PROCESS_DEBUG_EVENT:
			printf("CreateProcess\n");
			break;

		case EXIT_THREAD_DEBUG_EVENT:
			printf("ExitThread\n");
			break;

		case EXIT_PROCESS_DEBUG_EVENT:
			printf("ExitProcess\n");
			ContinueDebugEvent(debug_event.dwProcessId, debug_event.dwThreadId, DBG_CONTINUE);
			return 1;

		case LOAD_DLL_DEBUG_EVENT:
			printf("LoadDll\n");
			break;

		case UNLOAD_DLL_DEBUG_EVENT:
			printf("UnloadDll\n");
			break;

		case OUTPUT_DEBUG_STRING_EVENT:
			printf("OutputDebugString\n");
			break;

		case RIP_EVENT:
			printf("RipEvent\n");
			break;

		default:
			printf("Unexpected debug event\n");
			break;
		}

		ContinueDebugEvent(debug_event.dwProcessId, debug_event.dwThreadId, DBG_EXCEPTION_NOT_HANDLED);

	}



	return TRUE;

}



int main() {

	STARTUPINFO si = { 0 };
	PROCESS_INFORMATION pi = { 0 };
	si.cb = sizeof(si);


	char cmdline[] = "notepad.exe";

	BOOL process = CreateProcessA(NULL, cmdline, NULL, NULL, FALSE, DEBUG_ONLY_THIS_PROCESS | CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi );

	if (!process) {
		printf("CreateProcess have Failed with the error code %d \n", GetLastError());
		return 1;
	}
	
	DebugLoop();


	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);

	return 0;


}