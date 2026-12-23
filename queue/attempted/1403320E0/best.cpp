// Iblis-Codex: CLIENTS_FillCharacterPreviewInfo (Source/D2Game/GAME/Clients.cpp).
#include "D2Assert.h"
extern "C" void* __cdecl memset(void*, int, unsigned long long);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(memset, memcpy, strlen)

struct D2GameStrc
{
    char aPad000[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2StatListStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    unsigned int dwClassId;                 // 0x004
    int dwUnitId;                           // 0x008
    unsigned int dwAnimMode;                // 0x00C
    char aPad010[0x78];
    D2StatListStrc* pStatListEx;            // 0x088
    char aPad090[0x12D];
    unsigned char nVersion;                 // 0x1BD
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char aPad004[0xA];
    unsigned short nSaveFlags;              // 0x00E
    char aPad010[0x28C];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char aPad2A4[4];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char aPad2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char aPad2E8[0x228];
    unsigned int dwFlags;                   // 0x510
    char aPad514[0x8E];
    unsigned short nGuildFlags;             // 0x5A2
    unsigned int dwGuildTag;                // 0x5A4
    char aPad5A8[0x1C];
    unsigned char nGuildBgColor;            // 0x5C4
    unsigned char nGuildFgColor;            // 0x5C5
    unsigned char nGuildEmblem;             // 0x5C6
};
#pragma pack(push, 1)
struct D2CharacterPreviewStrc
{
    unsigned char aVersion[2];              // 0x00
    unsigned char aComponents[11];          // 0x02
    unsigned char nClass;                   // 0x0D
    unsigned char aComponentColors[11];     // 0x0E
    unsigned char nLevel;                   // 0x19
    unsigned char aClientFlags[2];          // 0x1A
    unsigned char aGuildFlags[2];           // 0x1C
    unsigned char nGuildBgColor;            // 0x1E
    unsigned char nGuildFgColor;            // 0x1F
    unsigned char nGuildEmblem;             // 0x20
    unsigned int dwGuildTag;                // 0x21
};
#pragma pack(pop)

D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nId);   // 0x00000001403772D0
void* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nStat, void* pRecord);   // 0x0000000140250F10
void sub_0000000140289750(D2UnitStrc* pUnit, unsigned char* pComponents, unsigned char* pColors);   // 0x0000000140289750

__forceinline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}
__forceinline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat)
{
    D2StatListStrc* const pStatList = pUnit->pStatListEx;
    if (!pStatList)
        return 0;
    void* const pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, nStat << 16, pRecord);
}
__forceinline void FOG_Encode14BitsToString(unsigned char* pString, unsigned int nValue)
{
    pString[0] = (unsigned char)(nValue | 0x80);
    pString[1] = (unsigned char)((nValue >> 7) | 0x80);
}
__forceinline unsigned long long SStrLen(const char* sz) { return strlen(sz); }

// Writes the character's preview (class, level, looks, flags, guild) into the string the realm shows it from.
// 0x00000001403320E0
void sub_00000001403320E0(D2ClientStrc* pClient, char* szInfo)
{
    D2CharacterPreviewStrc* const pPreview = reinterpret_cast<D2CharacterPreviewStrc*>(szInfo);
    FOG_Encode14BitsToString(pPreview->aVersion, 0x11);
    D2_ASSERT(pClient);
    D2UnitStrc* const pPlayer = CLIENTS_GetPlayerFromClient(pClient);
    if (!pPlayer)
        return;

    unsigned char aComponents[16];
    unsigned char aGfx[16];
    const unsigned char nLevel = (unsigned char)STATLIST_UnitGetStatValue(pPlayer, 12);
    const unsigned int nClassId = pPlayer->dwClassId;

    memset(aComponents, 0xFF, sizeof(aComponents));
    sub_0000000140289750(pPlayer, aComponents, aGfx);
    memcpy(pPreview->aComponents, aComponents, sizeof(pPreview->aComponents));
    pPreview->nClass = (unsigned char)nClassId < 8 ? (unsigned char)nClassId + 1 : 1;

    memset(aComponents, 0xFF, sizeof(aComponents));
    sub_0000000140289750(pPlayer, aGfx, aComponents);
    for (long long i = 0; i < 16; ++i)
    {
        if (!aComponents[i])
            aComponents[i] = 0xFF;
    }
    memcpy(pPreview->aComponentColors, aComponents, sizeof(pPreview->aComponentColors));

    const unsigned char nLevelIndex = nLevel - 1;
    pPreview->nLevel = nLevelIndex <= 98 ? nLevel : 1;

    unsigned short nFlags = pClient->nSaveFlags;
    if ((pPlayer->dwAnimMode == 17 || pPlayer->dwAnimMode == 0) && (nFlags & 4))
        nFlags |= 8;
    else
        nFlags &= 0xFFF7;
    FOG_Encode14BitsToString(pPreview->aClientFlags, nFlags);
    FOG_Encode14BitsToString(pPreview->aGuildFlags, pClient->nGuildFlags);

    unsigned char nBgColor = pClient->nGuildBgColor;
    unsigned char nFgColor = pClient->nGuildFgColor;
    unsigned char nEmblem = pClient->nGuildEmblem;
    if (!nBgColor)
        nBgColor = 0xFF;
    if (!nFgColor)
        nFgColor = 0xFF;
    if (!nEmblem)
        nEmblem = 0xFF;
    pPreview->nGuildBgColor = nBgColor;
    pPreview->nGuildFgColor = nFgColor;
    pPreview->nGuildEmblem = nEmblem;
    pPreview->dwGuildTag = pClient->dwGuildTag;
    szInfo[0x22] = pClient->pGame->nVersion;

    const unsigned short nBadFlags = nFlags & 3;
    if (nLevelIndex > 98 || (unsigned char)nClassId >= 8 || nBadFlags || SStrLen(szInfo) != 0x21)
        *szInfo = 0;
}
