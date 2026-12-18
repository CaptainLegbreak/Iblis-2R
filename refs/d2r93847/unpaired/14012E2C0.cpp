// Client handler for the item-action packet (SCmdItemEx, 0x9C). Shape from Iblis-Codex's
// SCMD_HandleItemActionWorld (SCmd.cpp); D2R copies the packet into a zeroed local after a length check and
// verifies that unit-only actions never arrive here.
#include "D2Assert.h"

typedef unsigned long long size_t;

extern "C" void* memset(void* pDest, int nValue, size_t nSize);
extern "C" void* memcpy(void* pDest, const void* pSrc, size_t nSize);
#pragma intrinsic(memset, memcpy)

struct SCmdItemEx
{
    unsigned char nCmd;                              // +0x00
    unsigned char nAction;                           // +0x01
    unsigned char nSize;                             // +0x02
    unsigned char _unk0x03[0x5];
    unsigned char bBuf[0xF4];                        // +0x08
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportAssertMessage(D2AssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50
void sub_000000014122A220(const char* szTitle, const char* szExpression, const char* szMessage, const char* szFile, int nLine, void* pArg);   // 0x000000014122A220
void sub_00000001409E5850(const char* szFormat, ...);   // 0x00000001409E5850
void sub_00000001401C6B60(SCmdItemEx* pCmd);   // 0x00000001401C6B60
void sub_00000001401C4C30(SCmdItemEx* pCmd);   // 0x00000001401C4C30
void sub_00000001401C3120(SCmdItemEx* pCmd);   // 0x00000001401C3120
void sub_00000001401C4DB0(SCmdItemEx* pCmd);   // 0x00000001401C4DB0
void sub_00000001401C6CC0(SCmdItemEx* pCmd);   // 0x00000001401C6CC0
void sub_00000001401C37F0(SCmdItemEx* pCmd);   // 0x00000001401C37F0
void sub_00000001401C5B20(SCmdItemEx* pCmd);   // 0x00000001401C5B20
void sub_00000001401C6E00(SCmdItemEx* pCmd);   // 0x00000001401C6E00
void sub_00000001401C6770(SCmdItemEx* pCmd);   // 0x00000001401C6770
void sub_00000001401C48A0(SCmdItemEx* pCmd);   // 0x00000001401C48A0

// 0x000000014012E2C0
void SCMD_HandleItemActionWorld(const SCmdItemEx* pPacket)
{
    SCmdItemEx tCmd;
    memset(&tCmd, 0, sizeof(tCmd));
    const size_t cmdSize = pPacket->nSize;
    if (cmdSize >= 8 && cmdSize <= sizeof(tCmd))
    {
        memcpy(&tCmd, pPacket, cmdSize);
        switch (tCmd.nAction)
        {
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 16:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
            if ([](...) -> bool
            {
#line 4610 "D2Client\\src\\Game\\SCmd.cpp"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"These should be scmd_itemunitex messages!\"", "Verification Failed", "BC_VERIFY: 0" };
                return D2_ReportAssertMessage(reinterpret_cast<D2AssertSite*>(&site), "These should be scmd_itemunitex messages!");
            }())
                __debugbreak();
            break;
        case 0:
            sub_00000001401C6B60(&tCmd);
            break;
        case 1:
            sub_00000001401C4C30(&tCmd);
            break;
        case 2:
            sub_00000001401C3120(&tCmd);
            break;
        case 3:
            sub_00000001401C4DB0(&tCmd);
            break;
        case 10:
            sub_00000001401C6CC0(&tCmd);
            break;
        case 13:
            sub_00000001401C37F0(&tCmd);
            break;
        case 14:
            sub_00000001401C5B20(&tCmd);
            break;
        case 15:
            sub_00000001401C6E00(&tCmd);
            break;
        case 17:
            sub_00000001401C6770(&tCmd);
            break;
        case 11:
        case 12:
            sub_00000001401C48A0(&tCmd);
            break;
        default:
            sub_00000001409E5850("SCMD_ITEMEX:      cmd=%d\n", tCmd.nAction);
            break;
        }
    }
    else
    {
        sub_000000014122A220("Malformed Command", "cmdSize >= offsetof(SCmdItemEx, bBuf) && cmdSize <= sizeof(*cmd)", "Invalid length for SCmdItemEx", "D2Client\\src\\Game\\SCmd.cpp", 4588, nullptr);
    }
}
