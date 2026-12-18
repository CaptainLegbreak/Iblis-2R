// Adapted from Iblis-Codex PLAYERPETS_RelocatePet (1.14d, Source/D2Game/Player/PlayerPets.cpp) and D2MOO (MIT). D2R
// keeps the acts in a blz::vector and sets the unit's act through UNITS_SetDrlgAct.
#include "D2Assert.h"

typedef unsigned long long Size;

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2DrlgActStrc;
struct D2DynamicPathStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};
bool D2_ReportSizeComparison(D2DetailedAssertSite*, const Size*, const Size*); // 0x0000000140075BF0

struct D2ActVector
{
    D2DrlgActStrc** pData;
    Size nSize;
    Size nCapacity;

    __forceinline D2DrlgActStrc*& get(Size n)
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
};

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x89];
    D2ActVector tActs;                               // +0x190
};

int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void sub_0000000140342670(D2DynamicPathStrc* pPath, int nMask);   // 0x0000000140342670
unsigned char UNITS_GetActNumber(const D2UnitStrc* pUnit);   // 0x0000000140349440
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void UNITS_SetDrlgAct(D2UnitStrc* pUnit, unsigned char nAct, D2DrlgActStrc* pAct);   // 0x000000014034D730
void UNITS_SetRoomNeedsUpdate(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DCF0
void sub_000000014034F490(D2UnitStrc* pUnit, int bSet);   // 0x000000014034F490
void sub_0000000140381890(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140381890
void UNITROOM_RefreshUnit(D2UnitStrc* pUnit);   // 0x000000014038EBF0
int MONSTERS_IsDead(D2UnitStrc* pMonster);   // 0x00000001403AF150
void sub_000000014048F4F0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x000000014048F4F0
void sub_0000000140542440(D2GameStrc* pGame, D2UnitStrc* pUnit, bool bArg);   // 0x0000000140542440
unsigned char DRLG_GetActNoFromLevelId(unsigned char nDataSet, int nLevelId);

// 0x0000000140501DF0
void sub_0000000140501DF0(D2GameStrc* pGame, D2UnitStrc* pPet, D2UnitStrc* pOwner, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2ActiveRoomStrc* pPetRoom = UNITS_GetRoom(pPet);
    if (pRoom)
    {
        const unsigned char nAct = DRLG_GetActNoFromLevelId(pGame->nDataSet, DUNGEON_GetLevelIdFromRoom(pRoom));
        if (UNITS_GetActNumber(pPet) != nAct)
        {
            sub_0000000140381890(sub_000000014034AE80(pPet), pPet, nullptr, 0, 0);
        }
    }

    sub_0000000140381890(sub_000000014034AE80(pPet), pPet, pRoom, nX, nY);

    if (pRoom != pPetRoom)
    {
        UNITS_SetRoomNeedsUpdate(pPet, 1);
        sub_000000014048F4F0(pGame, pPet, pPetRoom);
    }

    const unsigned char nAct = DRLG_GetActNoFromLevelId(pGame->nDataSet, DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pPet)));
    UNITS_SetDrlgAct(pPet, nAct, pGame->tActs.get(nAct));
    sub_000000014034F490(pPet, 1);
    UNITROOM_RefreshUnit(pPet);

    sub_0000000140542440(pGame, pPet, true);
    if (!MONSTERS_IsDead(pPet) && sub_000000014034AE80(pPet))
    {
        sub_0000000140342670(sub_000000014034AE80(pPet), 0x100);
    }
}
