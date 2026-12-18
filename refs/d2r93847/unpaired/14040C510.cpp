// 0x000000014040C510  Source/D2Game/Player/PlrMsgCheats.cpp
// A magic-prefix spawn cheat handler (D2R-only): for every spawnable magic prefix of the data set's affix table
// (the prefix rows start at +0x20), numbered from the argument's first index up to its second ("a,b"; a single
// number spawns that one prefix, no argument all of them), drops a magic item (quality 4) of the first cheat item
// that fits the prefix's item types (0x1404189B0) at a free spot near the player (0x14043DE10) with that prefix,
// flagged as a cheat item unless cheat items are saved. Reports an error when the item could not be created.
// Always returns 1. Handler signature as the cheat table's other entries use it: (game, player, arguments).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SeedStrc;

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" char* __cdecl strtok(char* szString, const char* szDelimiters);

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x21];
    unsigned short wGameFlags;                       // +0x128
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2MagicAffixTxt
{
    char szName[0x54];                               // +0x00
    unsigned char nSpawnable;                        // +0x54
    char _unk0x55[0x8C - 0x55];
};

struct D2MagicAffixTable
{
    const D2MagicAffixTxt* pRows;                    // +0x00
    unsigned long long nCount;                       // +0x08
    char _unk0x10[0x10];
    const D2MagicAffixTxt* pPrefixes;                // +0x20
};

struct D2ItemTypeFilterTxt;

struct D2ItemGenStrc
{
    D2UnitStrc* pOwner;                              // +0x00
    D2SeedStrc* pSeed;                               // +0x08
    D2GameStrc* pGame;                               // +0x10
    int nItemLevel;                                  // +0x18
    char _unk0x1C[0x4];
    unsigned int nItemId;                            // +0x20
    int nQuality;                                    // +0x24
    int nX;                                          // +0x28
    int nY;                                          // +0x2C
    D2ActiveRoomStrc* pRoom;                         // +0x30
    unsigned short wUnk38;                           // +0x38
    unsigned short wGameFlags;                       // +0x3A
    char _unk0x3C[0x4];
    int nUnk40;                                      // +0x40
    char _unk0x44[0xA8 - 0x44];
    int nMagicPrefix;                                // +0xA8
    char _unk0xAC[0xC8 - 0xAC];
};

extern int g_000000014238CF8C;   // 0x000000014238CF8C
extern bool g_000000014238CFDA;   // 0x000000014238CFDA

char* sub_00000001412D3FA8(const char* szString, int nChar);   // 0x00000001412D3FA8
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void sub_0000000141227840(char* szDest, unsigned long long nCount, const char* szSource);   // 0x0000000141227840
const D2MagicAffixTable* DATATBLS_GetMagicAffixTable(unsigned char nDataSet);   // 0x00000001403142F0
int sub_00000001404189B0(unsigned char nDataSet, const D2ItemTypeFilterTxt* pRecord);   // 0x00000001404189B0
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords); // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* sub_000000014043DE10(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords, D2CoordStrc* pFound, unsigned char nFlag);   // 0x000000014043DE10
// iblis: differs it returns the room holding the free spot (this caller passes it on as the item's room)
D2UnitStrc* sub_000000014043CD50(D2GameStrc* pGame, D2ItemGenStrc* pItemGen, int bApplyExplicit);   // 0x000000014043CD50
void UNITS_SetFlag(D2UnitStrc* pItem, int nFlag, int bSet);   // 0x000000014034E140
void ERRORMANAGER_RaiseErrorReport(int nType, const char* szFile, int nLine, const char* szFormat, ...);   // 0x00000001409E46C0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x000000014040C510
int PLRMSGCHEATS_CheatSpawnallmisc(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    int nFirst = 0;
    int nLast;
    int bRange;
    if (!sub_00000001412D3FA8(szArgs, ','))
    {
        nFirst = sub_00000001412DA3A4(szArgs);
        nLast = nFirst + 1;
        bRange = 1;
    }
    else
    {
        char szBuffer[100];
        sub_0000000141227840(szBuffer, sizeof(szBuffer), szArgs);
        const char* szToken = strtok(szBuffer, ", ");
        if (szToken)
        {
            nFirst = sub_00000001412DA3A4(szToken);
            szToken = strtok(nullptr, ", ");
            if (szToken)
            {
                nLast = sub_00000001412DA3A4(szToken);
                bRange = 1;
                goto Parsed;
            }
        }
        nLast = 0x7FFFFFFF;
        bRange = 0;
    }
Parsed:
    const int nStart = bRange ? nFirst : 0;

    const D2MagicAffixTable* pTable = DATATBLS_GetMagicAffixTable(pGame->nDataSet);
#line 1588 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    D2_ASSERT(pTable);

    const unsigned long long nPrefixes = &pTable->pRows[pTable->nCount] - pTable->pPrefixes;
    for (unsigned long long i = nStart; i < nPrefixes; ++i)
    {
        if (i >= static_cast<unsigned long long>(nLast))
        {
            return 1;
        }

        const D2MagicAffixTxt* pPrefix = &pTable->pPrefixes[i];
        if (!pPrefix || !pPrefix->nSpawnable)
        {
            continue;
        }

        const int nItemId = sub_00000001404189B0(pGame->nDataSet, reinterpret_cast<const D2ItemTypeFilterTxt*>(pPrefix));
        if (nItemId == -1)
        {
            continue;
        }

        D2CoordStrc tCoords;
        UNITS_GetCoords(pPlayer, &tCoords);
        D2CoordStrc tSpot;
        D2ActiveRoomStrc* pRoom = sub_000000014043DE10(pGame, UNITS_GetRoom(pPlayer), &tCoords, &tSpot, 1);
        if (!pRoom)
        {
            continue;
        }

        D2ItemGenStrc tItemGen;
        memset(&tItemGen, 0, sizeof(tItemGen));
        tItemGen.nItemId = nItemId;
        tItemGen.pOwner = pPlayer;
        tItemGen.wGameFlags = pGame->wGameFlags;
        tItemGen.nX = tSpot.nX;
        tItemGen.nY = tSpot.nY;
        tItemGen.nItemLevel = g_000000014238CF8C;
        tItemGen.pGame = pGame;
        tItemGen.nQuality = 3;
        tItemGen.pRoom = pRoom;
        tItemGen.wUnk38 = 1;
        tItemGen.nUnk40 = 4;
        tItemGen.nMagicPrefix = NarrowCast<int>(i + 1);
        D2UnitStrc* pItem = sub_000000014043CD50(pGame, &tItemGen, 0);
        if (!pItem)
        {
            ERRORMANAGER_RaiseErrorReport(1, "D2Game\\src\\Player\\PlrMsgCheats.cpp", 1623, "Problems with magic prefix: %d!", NarrowCast<int>(i));
        }
        else if (!g_000000014238CFDA)
        {
            UNITS_SetFlag(pItem, 0x8000, 1);
        }
    }

    return 1;
}
