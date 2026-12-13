// FOG_DisplayHalt (ErrorManager.cpp). Shape from Iblis-Codex's 1.14d body (0x00408A60, credit Codex): the D2R
// build closes the network client before the report and passes the return address as the report's argument.
#include "D2Assert.h"

void ERRORMANAGER_RaiseErrorReport(int nType, const char* szFile, int nLine, const char* szFormat, ...);   // 0x00000001407C0590
void sub_0000000140821320();   // 0x0000000140821320
void sub_0000000140822F80(void* pClient);   // 0x0000000140822F80
void sub_00000001407D04B0();   // 0x00000001407D04B0

struct Network_1407C0350
{
    char unk0x00[0x10];
    void* pClient;                          // 0x10
};
extern Network_1407C0350* g_0000000141DEA290;   // 0x0000000141DEA290
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x00000001407C0350
void FOG_DisplayHalt(int nCategory, const char* szMessage, const char* pReturnAddress, int nLine)
{
    sub_0000000140821320();
    if (g_0000000141DEA290->pClient)
        sub_0000000140822F80(g_0000000141DEA290->pClient);
    ERRORMANAGER_RaiseErrorReport(nCategory, g_00000001415F6C40, nLine, "Unrecoverable internal error %p", pReturnAddress);
    sub_00000001407D04B0();
}
