// 0x000000014040C1F0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "testmagicprefixes" cheat handler: drops one item for each magic prefix of the data set's affix table (the
// prefix rows, +0x18 to +0x20, 0x8C bytes each) from the first given index (to the second when two are given as
// "first, last"; a single number spawns that one) at a free spot near the player (0x14043DE10): the item is the first
// cheat item fitting the affix's item types (0x1404189B0), magic (4) with that prefix, the game's item level
// (0x14238CF8C), flagged as a cheat item unless cheat items are saved; a failed creation raises an error report
// (with the original's "suffix" wording). Handler signature as the cheat table's other entries use it.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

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

struct D2ItemTypeFilterTxt
{
    char _unk0x00[0x54];
    unsigned char nSpawnable;                        // +0x54
    char _unk0x55[0x37];
};

struct D2MagicAffixTable
{
    char _unk0x00[0x18];
    const D2ItemTypeFilterTxt* pPrefixesBegin;       // +0x18
    const D2ItemTypeFilterTxt* pPrefixesEnd;         // +0x20
};

struct D2ItemGenStrc
{
    D2UnitStrc* pOwner;                              // +0x00
    char _unk0x08[0x8];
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
    char _unk0x44[0x70];
    int nMagicPrefix;                                // +0xB4
    char _unk0xB8[0xC8 - 0xB8];
};

extern int g_000000014238CF8C;   // 0x000000014238CF8C
extern bool g_000000014238CFDA;   // 0x000000014238CFDA

const char* sub_00000001412D3FA8(const char* szString, int nChar);   // 0x00000001412D3FA8
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void sub_0000000141227840(char* szDest, unsigned long long nCount, const char* szSource);   // 0x0000000141227840
const D2MagicAffixTable* DATATBLS_GetMagicAffixTable(unsigned char nDataSet);   // 0x00000001403142F0
int sub_00000001404189B0(unsigned char nDataSet, const D2ItemTypeFilterTxt* pRecord);   // 0x00000001404189B0
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* sub_000000014043DE10(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords, D2CoordStrc* pFound, unsigned char nFlag);   // 0x000000014043DE10
// iblis: differs it returns the room holding the free spot (this caller passes it on as the item's room)
D2UnitStrc* sub_000000014043CD50(D2GameStrc* pGame, D2ItemGenStrc* pItemGen, int bApplyExplicit);   // 0x000000014043CD50
void ERRORMANAGER_RaiseErrorReport(int nType, const char* szFile, int nLine, const char* szFormat, ...);   // 0x00000001409E46C0
void UNITS_SetFlag(D2UnitStrc* pUnit, int nFlag, int bSet);   // 0x000000014034E140

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x000000014040C1F0
int PLRMSGCHEATS_CheatTestmagicprefixes(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    int nFirst = 0;
    int nLast;
    int bValid;
    if (!sub_00000001412D3FA8(szArgs, ','))
    {
        nFirst = sub_00000001412DA3A4(szArgs);
        nLast = nFirst + 1;
        bValid = 1;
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
                bValid = 1;
                goto parsed;
            }
        }

        nLast = 0x7FFFFFFF;
        bValid = 0;
    }

parsed:
    const int nStart = bValid ? nFirst : 0;
    const D2MagicAffixTable* pAffixTable = DATATBLS_GetMagicAffixTable(pGame->nDataSet);
#line 1527 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    D2_ASSERT(pAffixTable);

    const unsigned long long nCount = pAffixTable->pPrefixesEnd - pAffixTable->pPrefixesBegin;
    int nResult = 1;
    for (unsigned long long i = nStart; i < nCount; ++i)
    {
        if (i >= (unsigned long long)nLast)
        {
            return 1;
        }

        const D2ItemTypeFilterTxt* pAffix = &pAffixTable->pPrefixesBegin[i];
        if (!pAffix || !pAffix->nSpawnable)
        {
            continue;
        }

        const int nItemId = sub_00000001404189B0(pGame->nDataSet, pAffix);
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
#line 1562 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
            ERRORMANAGER_RaiseErrorReport(1, __FILE__, __LINE__, "Problems with magic suffix: %d!", NarrowCast<int>(i));
        }
        else if (!g_000000014238CFDA)
        {
            UNITS_SetFlag(pItem, 0x8000, 1);
        }
    }

    return nResult;
}
