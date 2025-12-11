#include <stdio.h>
#include <string.h>
#include <conio.h>      // For _getch()
#include <windows.h>    // For Sleep()
#include "visa.h"       // Ensure NI-VISA is installed and visa.h is in include path

int main() {
    ViSession rm = VI_NULL;
    ViSession inst = VI_NULL;
    ViStatus status;
    ViUInt32 retCount;
	int Soak_counter =0;
    char buffer[256] = {0};
	HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);

    // 1) Open VISA Resource Manager

	while(1) {
		status = viOpenDefaultRM(&rm);
		if (status < VI_SUCCESS) {
			printf("Error: viOpenDefaultRM failed (status=%ld)\n", status);
			_getch();
			return -1;
		}

		// 2) Open GPIB instrument at address 9 (modify if needed)
		status = viOpen(rm, "GPIB0::9::INSTR", VI_NULL, VI_NULL, &inst);
		if (status < VI_SUCCESS) {
			printf("Error: viOpen failed (status=%ld)\n", status);
			viClose(rm);
			_getch();
			return -2;
		}
		// 3) Configure timeout and termination
		viSetAttribute(inst, VI_ATTR_TMO_VALUE, 5000); // 5 seconds timeout
		viSetAttribute(inst, VI_ATTR_TERMCHAR, '\n');
		viSetAttribute(inst, VI_ATTR_TERMCHAR_EN, VI_TRUE);

		printf("\nSelect function (NOTE: GPIB address is 9) :\n");
		printf("1. Read DUT-K\n");
		printf("2. Change to HOT\n");
		printf("3. Change to AMBIENT\n");
		printf("4. Change to COLD\n");
		printf("0. Quit\n\n");
		Soak_counter=0;

		FlushConsoleInputBuffer(hStdin);		
		char function_select = _getch();
		if (function_select=='1') {
			while (!_kbhit()) {
				// 4) Send SCPI command to read DUT temperature
				const char *cmd = "TMPD?\n"; // Query DUT temperature
				status = viWrite(inst, (ViBuf)cmd, (ViUInt32)strlen(cmd), &retCount);
				if (status < VI_SUCCESS) {
					printf("Error: viWrite failed (status=%ld)\n", status);
					break;
				}

				// 5) Read response
				status = viRead(inst, (ViBuf)buffer, sizeof(buffer)-1, &retCount);
				if (status >= VI_SUCCESS) {
					buffer[retCount] = '\0';
					printf("DUT-K value: %s", buffer);
				} else {
					printf("Error: viRead failed (status=%ld)\n", status);
				}

				Soak_counter++;
				printf("Soaking counter: %d\n\n", Soak_counter);
				Sleep(1000); // Wait 1 second before next read
			}
			// 6) Close sessions
			viClose(inst);
			viClose(rm);
		}
		else if (function_select=='2') {
			const char* cmd = "SETN 0\n";  // 切換到 HOT 預設溫度
			status = viWrite(inst, (ViBuf)cmd, (ViUInt32)strlen(cmd), &retCount);
			if (status < VI_SUCCESS) {
				printf("viWrite failed: %ld\n", status);
			} else {
				printf("Changed to HOT\n");
			}
		}
		else if (function_select=='3') {
			const char* cmd = "SETN 1\n";  // 切換到 AMBIENT 預設溫度
			status = viWrite(inst, (ViBuf)cmd, (ViUInt32)strlen(cmd), &retCount);
			if (status < VI_SUCCESS) {
				printf("viWrite failed: %ld\n", status);
			} else {
				printf("Changed to AMBIENT\n");
			}
		}
		else if (function_select=='4') {
			const char* cmd = "SETN 2\n";  // 切換到 COLD 預設溫度
			status = viWrite(inst, (ViBuf)cmd, (ViUInt32)strlen(cmd), &retCount);
			if (status < VI_SUCCESS) {
				printf("viWrite failed: %ld\n", status);
			} else {
				printf("Changed to COLD\n");
			}
		}
		else if (function_select=='0')
			break;
		else
			printf("Wrong input, please select again!\n");
	}

    printf("\nStopped reading, press any key to terminate...\n");
	FlushConsoleInputBuffer(hStdin);
	_getch();
    return 0;
}
