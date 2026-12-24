// FOG_DisplayHalt (ErrorManager.cpp). Shape from Iblis-Codex's 1.14d body (0x00408A60, credit Codex): the D2R
// build closes the network client before the report and passes the return address as the report's argument.
#include "D2Assert.h"

void ERRORMANAGER_RaiseErrorReport(int nType, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014074FDA0
void sub_00000001407B0200();   // 0x00000001407B0200
void sub_00000001407B1E60(void* pClient);   // 0x00000001407B1E60
void sub_000000014075F570();   // 0x000000014075F570

struct Network_14074FB60
{
    char unk0x00[0x10];
    void* pClient;                          // 0x10
};
extern Network_14074FB60* g_0000000141CFB088;   // 0x0000000141CFB088

// 0x000000014074FB60
void FOG_DisplayHalt(int nCategory, const char* szMessage, const char* pReturnAddress, int nLine)
{
    sub_00000001407B0200();
    if (g_0000000141CFB088->pClient)
        sub_00000001407B1E60(g_0000000141CFB088->pClient);
    ERRORMANAGER_RaiseErrorReport(nCategory, "", nLine, "Unrecoverable internal error %p", pReturnAddress);
    sub_000000014075F570();
}
