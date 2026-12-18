// 0x0000000140411710  Source/D2Game/Player/PlrMsgCheats.cpp
// A set-item spawn cheat handler (D2R-only): walks Sets.txt (one set with "!<set>", else all of them) and numbers
// the sets' items in order; every item numbered from the argument's first index up to its second ("a,b"; a single
// number spawns that one item, nothing all of them) is dropped as a set item (quality 5) of its base item at a free
// spot near the player (0x14043DE10) with fresh seeds from the player's seed (set 29 also sets flag 1 at +0xC0). A
// drop whose set item index (0x14036CE70) is neither the running number nor the row's id is removed again;
// otherwise it is flagged as a cheat item unless cheat items are saved, and with the argument "destroy" removed at
// once (0x140417D80 with the item filter 0x140416500). Always returns 1. Handler signature as the cheat table's
// other entries use it: (game, player, arguments).
#include "D2Assert.h"

using Size = unsigned long long;

struct D2UnitStrc;
struct D2ActiveRoomStrc;

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" char* __cdecl strtok(char* szString, const char* szDelimiters);
extern "C" int __cdecl strcmp(const char* szLeft, const char* szRight);
#pragma intrinsic(strcmp)

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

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

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2SetItemsTxt
{
    short nSetItemId;                                // +0x00
    char _unk0x02[0x26];
    unsigned int dwItemCode;                         // +0x28
};

struct D2SetsTxt
{
    char _unk0x000[0xC];
    int nSetItems;                                   // +0x0C
    char _unk0x010[0x120];
    const D2SetItemsTxt* pSetItems[6];               // +0x130
};

struct D2SetsVector
{
    D2SetsTxt* pData;
    Size nSize;
    __forceinline const D2SetsTxt& operator[](Size n) const
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }
    Size size() const { return nSize; }
};

struct D2DataTables
{
    unsigned char pad0x0000[0x1388];
    D2SetsVector setsTbl;                            // +0x1388
};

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
    int bForce;                                      // +0x3C
    int nUnk40;                                      // +0x40
    char _unk0x44[0xC];
    int nItemIndex;                                  // +0x50
    unsigned int dwFlags1;                           // +0x54
    unsigned int dwSeed;                             // +0x58
    unsigned int dwItemSeed;                         // +0x5C
    char _unk0x60[0x60];
    unsigned int dwFlags2;                           // +0xC0
    char _unk0xC4[0x4];
};

typedef int (*UNITFILTER)(D2UnitStrc* pUnit);

extern int g_000000014238CF8C;   // 0x000000014238CF8C
extern bool g_000000014238CFDA;   // 0x000000014238CFDA

char* sub_00000001412D3FA8(const char* szString, int nChar);   // 0x00000001412D3FA8
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void sub_0000000141227840(char* szDest, unsigned long long nCount, const char* szSource);   // 0x0000000141227840
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int DATATBLS_GetItemIndexFromCode(unsigned int nDataSet, unsigned int nCode);   // 0x0000000140313EF0
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords); // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
D2ActiveRoomStrc* sub_000000014043DE10(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords, D2CoordStrc* pFound, unsigned char nFlag);   // 0x000000014043DE10
// iblis: differs it returns the room holding the free spot (this caller passes it on as the item's room)
D2UnitStrc* sub_000000014043CD50(D2GameStrc* pGame, D2ItemGenStrc* pItemGen, int bApplyExplicit);   // 0x000000014043CD50
int sub_000000014036CE70(D2UnitStrc* pItem);   // 0x000000014036CE70
void UNITS_FreeCollisionPath(D2UnitStrc* pUnit);   // 0x0000000140348B00
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit);   // 0x000000014038EFE0
void sub_000000014043EC10(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x000000014043EC10
void sub_0000000140418F80(D2UnitStrc* pItem);   // 0x0000000140418F80
void sub_000000014043C910(D2UnitStrc* pItem, int nArg);   // 0x000000014043C910
void UNITS_SetFlag(D2UnitStrc* pItem, int nFlag, int bSet);   // 0x000000014034E140
int sub_0000000140417D80(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pArg, UNITFILTER pfFilter, D2UnitStrc* pData);   // 0x0000000140417D80
int sub_0000000140416500(D2UnitStrc* pUnit);   // 0x0000000140416500

inline const D2SetsTxt* DATATBLS_GetSetsTxtRecord(unsigned char nDataFlag, int nIndex)
{
    const D2DataTables* dataTable = DATATBLS_GetDataTables(nDataFlag);
    if (!(nIndex >= 0 && size_t(nIndex) < dataTable->setsTbl.size()))
    {
        if ([](...) -> bool
        {
#line 1838 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nIndex >= 0 && size_t(nIndex) < dataTable->setsTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }
    if (nIndex >= 0 && size_t(nIndex) < dataTable->setsTbl.size())
        return &dataTable->setsTbl[size_t(nIndex)];
    return nullptr;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline bool PLRMSGCHEATS_ParseRange(const char* szArgs, int* pFirst, int* pLast)
{
    if (!sub_00000001412D3FA8(szArgs, ','))
    {
        *pFirst = sub_00000001412DA3A4(szArgs);
        *pLast = *pFirst + 1;
        return true;
    }

    char szBuffer[100];
    sub_0000000141227840(szBuffer, sizeof(szBuffer), szArgs);
    const char* szToken = strtok(szBuffer, ", ");
    if (!szToken)
    {
        return false;
    }
    *pFirst = sub_00000001412DA3A4(szToken);
    szToken = strtok(nullptr, ", ");
    if (!szToken)
    {
        return false;
    }
    *pLast = sub_00000001412DA3A4(szToken);
    return true;
}

// 0x0000000140411710
int PLRMSGCHEATS_CheatChampions(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int bKeep = strcmp(szArgs, "destroy");

    int nSetId = 0x7FFFFFFE;
    int nFirst;
    int nLast;
    if (szArgs[0] == '!' && (nSetId = sub_00000001412DA3A4(szArgs + 1)) != 0x7FFFFFFE
        || !PLRMSGCHEATS_ParseRange(szArgs, &nFirst, &nLast))
    {
        nFirst = 0;
        nLast = 0x7FFFFFFF;
    }
    else if (nLast <= 0)
    {
        return 1;
    }

    int nSet = nSetId == 0x7FFFFFFE ? 0 : nSetId;
    int nItem = 0;
    for (; nItem < nLast && nSet < nSetId + 1; ++nSet)
    {
        const D2SetsTxt* pSetsTxtRecord = DATATBLS_GetSetsTxtRecord(pGame->nDataSet, nSet);
        for (int i = 0; i < pSetsTxtRecord->nSetItems; ++i, ++nItem)
        {
            if (nItem < nFirst)
            {
                continue;
            }
            if (nItem >= nLast)
            {
                return 1;
            }

            D2CoordStrc tCoords;
            UNITS_GetCoords(pPlayer, &tCoords);
            D2CoordStrc tSpot;
            D2ActiveRoomStrc* pRoom = sub_000000014043DE10(pGame, UNITS_GetRoom(pPlayer), &tCoords, &tSpot, 1);
            if (!pRoom)
            {
                break;
            }

            D2ItemGenStrc tItemGen;
            memset(&tItemGen, 0, sizeof(tItemGen));
            tItemGen.wGameFlags = pGame->wGameFlags;
            tItemGen.pOwner = pPlayer;
            tItemGen.pGame = pGame;
            const unsigned int dwItemCode = pSetsTxtRecord->pSetItems[i]->dwItemCode;
            tItemGen.nItemId = DATATBLS_GetItemIndexFromCode(pGame->nDataSet, dwItemCode);
            tItemGen.nX = tSpot.nX;
            tItemGen.nY = tSpot.nY;
            tItemGen.nQuality = 3;
            tItemGen.pRoom = pRoom;
            tItemGen.dwSeed = SEED_RollRandomNumber(UNITS_GetSeed(pPlayer)) % 0x7FFFFFFF;
            tItemGen.dwItemSeed = SEED_RollRandomNumber(UNITS_GetSeed(pPlayer)) % 0x7FFFFFFF;
            tItemGen.nUnk40 = 5;
            tItemGen.wUnk38 = 1;
            tItemGen.nItemLevel = g_000000014238CF8C;
            tItemGen.nItemIndex = pSetsTxtRecord->pSetItems[i]->nSetItemId + 1;
            tItemGen.bForce = 1;
            if (nSet == 29)
            {
                tItemGen.dwFlags2 = 1;
            }
            D2UnitStrc* pItem = sub_000000014043CD50(pGame, &tItemGen, 0);
            const int nSetItemId = pItem ? sub_000000014036CE70(pItem) : -1;
            if (nSetItemId != nItem && nSetItemId != pSetsTxtRecord->pSetItems[i]->nSetItemId)
            {
                UNITS_FreeCollisionPath(pItem);
                UNITROOM_RemoveUnitFromRoom(pItem);
                sub_000000014043EC10(pGame, pItem);
                continue;
            }

            if (pItem)
            {
                sub_0000000140418F80(pItem);
                sub_000000014043C910(pItem, 0);
                if (!g_000000014238CFDA)
                {
                    UNITS_SetFlag(pItem, 0x8000, 1);
                }
            }

            if (!bKeep)
            {
                sub_0000000140417D80(pGame, pRoom, nullptr, sub_0000000140416500, nullptr);
            }
        }
    }

    return 1;
}
