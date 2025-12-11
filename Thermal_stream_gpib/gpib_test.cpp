#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "visa.h"  // Ensure NI-VISA is installed and visa.h is in include path

int main() {
    ViSession rm = VI_NULL;
    ViSession inst = VI_NULL;
    ViStatus status;
    ViUInt32 retCount;
    char buffer[256] = {0};

    // 1) Open VISA Resource Manager
    status = viOpenDefaultRM(&rm);
    if (status < VI_SUCCESS) {
        printf("Error: viOpenDefaultRM failed (status=%ld)\n", status);
        return -1;
    }

    // 2) Open GPIB instrument at address 9
    status = viOpen(rm, "GPIB0::9::INSTR", VI_NULL, VI_NULL, &inst);
    if (status < VI_SUCCESS) {
        printf("Error: viOpen failed (status=%ld)\n", status);
        viClose(rm);
        return -2;
    }

    // 3) Configure timeout and termination
    viSetAttribute(inst, VI_ATTR_TMO_VALUE, 5000); // 5 seconds timeout
    viSetAttribute(inst, VI_ATTR_TERMCHAR, '\n');
    viSetAttribute(inst, VI_ATTR_TERMCHAR_EN, VI_TRUE);

    // 4) Send *IDN? command
    const char *cmd = "*IDN?\n";
    status = viWrite(inst, (ViBuf)cmd, (ViUInt32)strlen(cmd), &retCount);
    if (status < VI_SUCCESS) {
        printf("Error: viWrite failed (status=%ld)\n", status);
        viClose(inst);
        viClose(rm);
        return -3;
    }

    // 5) Read response
    status = viRead(inst, (ViBuf)buffer, sizeof(buffer)-1, &retCount);
    if (status >= VI_SUCCESS) {
        buffer[retCount] = '\0';
        printf("Instrument Response: %s\n", buffer);
    } else {
        printf("Error: viRead failed (status=%ld)\n", status);
    }

    // 6) Close sessions
    viClose(inst);
    viClose(rm);
	_getch();
    return 0;
}
