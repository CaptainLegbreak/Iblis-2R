// 0x000000014040CD10  Source/D2Game/Player/PlrMsgCheats.cpp
// The "debugbreak" cheat handler (it spawns all misc items): with the argument 1, drops one of every misc item of the
// data set's Items.txt (the misc rows, +0x20 to +0x28, numbered after the weapons and armor) at a free spot near the player (0x14043DE10): quality
// 3, the game's item level (0x14238CF8C), created by 0x14043CD50, its graphics checked (0x140419130) and flagged as a
// cheat item unless cheat items are saved. Returns 1 only for the argument 1. Handler signature as the cheat table's
// other entries use it: (game, player, arguments).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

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

struct D2ItemsTxt
{
    unsigned char fields[0x1C0];                     // +0x00
};

struct D2ItemsTable
{
    const D2ItemsTxt* pRows;                         // +0x00
    unsigned long long nCount;                       // +0x08
    char _unk0x10[0x8];
    const D2ItemsTxt* pArmorBegin;                   // +0x18
    const D2ItemsTxt* pMiscBegin;                    // +0x20
    const D2ItemsTxt* pMiscEnd;                      // +0x28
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
    char _unk0x44[0xC8 - 0x44];
};

extern int g_000000014238CF8C;   // 0x000000014238CF8C
extern bool g_000000014238CFDA;   // 0x000000014238CFDA

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
const D2ItemsTable* DATATBLS_GetItemsTable(unsigned char nDataSet);   // 0x0000000140314180
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords); // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* sub_000000014043DE10(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords, D2CoordStrc* pFound, unsigned char nFlag);   // 0x000000014043DE10
// iblis: differs it returns the room holding the free spot (this caller passes it on as the item's room)
D2UnitStrc* sub_000000014043CD50(D2GameStrc* pGame, D2ItemGenStrc* pItemGen, int bApplyExplicit);   // 0x000000014043CD50
void sub_0000000140419130(D2UnitStrc* pItem);   // 0x0000000140419130
void sub_000000014034E140(D2UnitStrc* pItem, int nFlag, int bSet);   // 0x000000014034E140

template <typename T, typename U>
inline T NarrowCast(U nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nResult) == nValue && (nResult < T()) == (nValue < U()));
    return nResult;
}

// 0x000000014040CD10
int PLRMSGCHEATS_CheatDebugbreak(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    if (sub_00000001412DA3A4(szArgs) == 1)
    {
        const D2ItemsTable* pItemsTable = DATATBLS_GetItemsTable(pGame->nDataSet);
    #line 1812 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
        D2_ASSERT(pItemsTable);

        long long nItemId = pItemsTable->pMiscBegin - pItemsTable->pRows;
        const long long nMisc = pItemsTable->pMiscEnd - pItemsTable->pMiscBegin;
        for (long long i = 0; i < nMisc; ++i, ++nItemId)
        {
            if (!&pItemsTable->pMiscBegin[i])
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
            tItemGen.wGameFlags = pGame->wGameFlags;
            tItemGen.pOwner = pPlayer;
            tItemGen.pGame = pGame;
            tItemGen.nItemId = NarrowCast<unsigned int, long long>(nItemId);
            tItemGen.nX = tSpot.nX;
            tItemGen.nY = tSpot.nY;
            tItemGen.nItemLevel = g_000000014238CF8C;
            tItemGen.nQuality = 3;
            tItemGen.pRoom = pRoom;
            tItemGen.wUnk38 = 1;
            tItemGen.nUnk40 = 0;
            D2UnitStrc* pItem = sub_000000014043CD50(pGame, &tItemGen, 0);
            if (pItem)
            {
                sub_0000000140419130(pItem);
                if (!g_000000014238CFDA)
                {
                    sub_000000014034E140(pItem, 0x8000, 1);
                }
            }
        }

        return 1;
    }

    return 0;
}
