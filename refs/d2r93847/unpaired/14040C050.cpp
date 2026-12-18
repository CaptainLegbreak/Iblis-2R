// 0x000000014040C050  Source/D2Game/Player/PlrMsgCheats.cpp
// The "testmagicsuffixes" cheat handler: tells the player (chat packet 0x26 from "I") every magic affix of the
// game's data set whose name matches the argument (case-insensitive, 0x1412277D0), as '#<index> = "<name>" with
// Level <level>', or that none was found. Handler signature as the cheat table's other entries use it: (game,
// player, arguments).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MagicAffixTxt
{
    char szName[0x58];                               // +0x00
    int nLevel;                                      // +0x58
    char _unk0x5C[0x30];
};

struct D2MagicAffixTable
{
    D2MagicAffixTxt* pRows;                       // +0x00
    unsigned long long nCount;                     // +0x08
};

struct D2GSPacketSrv26
{
    unsigned char nHeader;                             // +0x00
    unsigned char nMessageType;                        // +0x01
    unsigned char nLanguageCode;                       // +0x02
    unsigned char nUnitType;                           // +0x03
    int nUnitGUID;                                     // +0x04
    unsigned char nMessageColor;                       // +0x08
    unsigned char nNameColor;                          // +0x09
    char szName[0x3D];                                 // +0x0A
    char szMessage[0x100];                             // +0x47
};

const D2MagicAffixTable* DATATBLS_GetMagicAffixTable(unsigned char nDataSet);   // 0x00000001403142F0
int sub_00000001412277D0(const char* szString1, const char* szString2);   // 0x00000001412277D0
int sub_0000000140416860(char* szDest, const char* szFormat, ...);   // 0x0000000140416860
void sub_0000000141227A80(char* szDest, unsigned long long nDestSize, const char* szSource, unsigned long long nCount);   // 0x0000000141227A80
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140477A30(D2ClientStrc* pClient, D2GSPacketSrv26* pPacket);   // 0x0000000140477A30

__forceinline void PLRMSGCHEATS_SendText(D2UnitStrc* pPlayer, D2GSPacketSrv26& tPacket, const char* szText)
{
    tPacket.nHeader = 0x26;
    tPacket.nMessageType = 2;
    tPacket.nLanguageCode = 0;
    tPacket.nUnitType = 2;
    tPacket.nUnitGUID = 0;
    tPacket.nMessageColor = 0;
    tPacket.szName[0] = 'I';
    tPacket.szName[1] = '\0';
    sub_0000000141227A80(tPacket.szMessage, sizeof(tPacket.szMessage), szText, sizeof(tPacket.szMessage));
    sub_0000000140477A30(SUNIT_GetClientFromPlayer(pPlayer), &tPacket);
}

// 0x000000014040C050
int PLRMSGCHEATS_CheatTestmagicsuffixes(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const D2MagicAffixTable* pTable = DATATBLS_GetMagicAffixTable(pGame->nDataSet);
#line 1489 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    D2_ASSERT(pTable);

    D2GSPacketSrv26 tPacket;
    char szText[0x80];
    bool bFound = false;
    int nIndex = 0;
    D2MagicAffixTxt* pEnd = pTable->pRows + pTable->nCount;
    for (D2MagicAffixTxt* pAffix = pTable->pRows; pAffix != pEnd; ++nIndex, ++pAffix)
    {
        if (!sub_00000001412277D0(pAffix->szName, szArgs))
        {
            sub_0000000140416860(szText, "#%d = \"%s\" with Level %d", nIndex, pAffix->szName, pAffix->nLevel);
            PLRMSGCHEATS_SendText(pPlayer, tPacket, szText);
            bFound = true;
        }
    }

    if (!bFound)
    {
        sub_0000000140416860(szText, "No affixes named \"%s\" found", szArgs);
        PLRMSGCHEATS_SendText(pPlayer, tPacket, szText);
    }

    return 1;
}
