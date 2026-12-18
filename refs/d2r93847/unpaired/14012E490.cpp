// 0x000000014012E490  Source/D2Client/Game/SCmd.cpp
// Client handler for the owned-item action packet (SCmdItemUnitEx, 0x9D). Shape from Iblis-Codex's
// SCMD_HandleItemActionOwned (SCmd.cpp) and its verified D2R sibling SCMD_HandleItemActionWorld (0x14012E2C0): D2R
// copies the packet into a zeroed local after a length check and verifies that world-only actions never arrive here.
#include "D2Assert.h"

typedef unsigned long long size_t;

extern "C" void* memset(void* pDest, int nValue, size_t nSize);
extern "C" void* memcpy(void* pDest, const void* pSrc, size_t nSize);
#pragma intrinsic(memset, memcpy)

struct SCmdItemUnitEx
{
    unsigned char nCmd;                              // +0x00
    unsigned char nAction;                           // +0x01
    unsigned char nSize;                             // +0x02
    unsigned char _unk0x03[0xA];
    unsigned char bBuf[0xF4];                        // +0x0D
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
void sub_00000001401C4300(SCmdItemUnitEx* pCmd);   // 0x00000001401C4300
void sub_00000001401C60A0(SCmdItemUnitEx* pCmd);   // 0x00000001401C60A0
void sub_00000001401C3A90(SCmdItemUnitEx* pCmd);   // 0x00000001401C3A90
void sub_00000001401C3E40(SCmdItemUnitEx* pCmd);   // 0x00000001401C3E40
void sub_00000001401C5CE0(SCmdItemUnitEx* pCmd);   // 0x00000001401C5CE0
void sub_00000001401C70D0(SCmdItemUnitEx* pCmd);   // 0x00000001401C70D0
void sub_00000001401C7830(SCmdItemUnitEx* pCmd);   // 0x00000001401C7830
void sub_00000001401C2CC0(SCmdItemUnitEx* pCmd);   // 0x00000001401C2CC0
void sub_00000001401C4670(SCmdItemUnitEx* pCmd);   // 0x00000001401C4670
void sub_00000001401C73B0(SCmdItemUnitEx* pCmd);   // 0x00000001401C73B0
void sub_00000001401C5060(SCmdItemUnitEx* pCmd);   // 0x00000001401C5060
void sub_00000001401C6540(SCmdItemUnitEx* pCmd);   // 0x00000001401C6540
void sub_00000001401C2B10(SCmdItemUnitEx* pCmd);   // 0x00000001401C2B10
void sub_00000001401C59F0(SCmdItemUnitEx* pCmd);   // 0x00000001401C59F0
void sub_00000001401C71A0(SCmdItemUnitEx* pCmd);   // 0x00000001401C71A0

// 0x000000014012E490
void sub_000000014012E490(const SCmdItemUnitEx* pPacket)
{
    SCmdItemUnitEx tCmd;
    memset(&tCmd, 0, sizeof(tCmd));
    const size_t cmdSize = pPacket->nSize;
    if (cmdSize >= 13 && cmdSize <= sizeof(tCmd))
    {
        memcpy(&tCmd, pPacket, cmdSize);
        switch (tCmd.nAction)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 17:
            if ([](...) -> bool
            {
#line 4683 "D2Client\\src\\Game\\SCmd.cpp"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"These should be scmd_itemex messages!\"", "Verification Failed", "BC_VERIFY: 0" };
                return D2_ReportAssertMessage(reinterpret_cast<D2AssertSite*>(&site), "These should be scmd_itemex messages!");
            }())
                __debugbreak();
            break;
        case 4:
            sub_00000001401C4300(&tCmd);
            break;
        case 5:
            sub_00000001401C60A0(&tCmd);
            break;
        case 6:
            sub_00000001401C3A90(&tCmd);
            break;
        case 7:
            sub_00000001401C3E40(&tCmd);
            break;
        case 8:
            sub_00000001401C5CE0(&tCmd);
            break;
        case 9:
            sub_00000001401C70D0(&tCmd);
            break;
        case 22:
            sub_00000001401C7830(&tCmd);
            break;
        case 16:
            sub_00000001401C2CC0(&tCmd);
            break;
        case 18:
            sub_00000001401C4670(&tCmd);
            break;
        case 19:
            sub_00000001401C73B0(&tCmd);
            break;
        case 20:
            sub_00000001401C5060(&tCmd);
            break;
        case 21:
            sub_00000001401C6540(&tCmd);
            break;
        case 23:
            sub_00000001401C2B10(&tCmd);
            break;
        case 24:
            sub_00000001401C59F0(&tCmd);
            break;
        case 25:
            sub_00000001401C71A0(&tCmd);
            break;
        default:
            sub_00000001409E5850("SCMD_ITEMUNITEX:  cmd=%d\n", tCmd.nAction);
            break;
        }
    }
    else
    {
        sub_000000014122A220("Malformed Command", "cmdSize >= offsetof(struct SCmdItemUnitEx, bBuf) && cmdSize <= sizeof(*cmd)", "Invalid length for SCmdItemUnitEx", "D2Client\\src\\Game\\SCmd.cpp", 4660, nullptr);
    }
}
