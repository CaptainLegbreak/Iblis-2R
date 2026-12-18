// Adapted from Iblis-Codex SUNIT_Restore (1.14d, Source/D2Game/Unit/SUnit.cpp) and D2MOO (MIT). D2R keeps the acts in
// a blz::vector, sets the act through UNITS_SetDrlgAct and frees and allocates paths without the game's memory pool.
#include "D2Assert.h"

typedef unsigned long long Size;

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2DrlgActStrc;
struct D2DynamicPathStrc;
struct D2ItemDataStrc
{
    char _unk0x00[0x30];
    int dwActionStamp;                               // +0x30
};

struct D2ObjectsTxt
{
    char _unk0x00[0xE0];
    unsigned char nHasCollision[8];                  // +0xE0
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};
bool D2_ReportAssertMessage(D2DetailedAssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50
// iblis: differs an assert with a message carries the detailed five-field record, not D2AssertSite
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

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    int dwUnitId;                                    // +0x08
    int dwAnimMode;                                  // +0x0C
};

int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void sub_0000000140342240(D2UnitStrc* pUnit, int nUnused);   // 0x0000000140342240
void PATH_SetFootprintCollisionMask(D2DynamicPathStrc* pPath, int nMask);   // 0x0000000140342670
void PATH_SetUnitCollisionPattern(D2UnitStrc* pUnit, int nCollisionPattern);   // 0x0000000140342720
void sub_0000000140342BB0(D2DynamicPathStrc* pPath);   // 0x0000000140342BB0
void sub_0000000140342C30(D2ActiveRoomStrc* pRoom, int nX, int nY, D2UnitStrc* pUnit, int nFlags);   // 0x0000000140342C30
void UNITS_BlockCollisionPath(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001403489A0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem); // 0x000000014034A500
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void UNITS_InitializeStaticPath(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014034D540
void UNITS_SetDrlgAct(D2UnitStrc* pUnit, unsigned char nAct, D2DrlgActStrc* pAct);   // 0x000000014034D730
void UNITS_SetRoomNeedsUpdate(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DCF0
void UNITS_SetFlag(D2UnitStrc* pUnit, int nFlag, int bSet);   // 0x000000014034E140
void UNITS_SetDynamicPath(D2UnitStrc* pUnit, D2DynamicPathStrc* pPath);   // 0x000000014034EAE0
void UNITROOM_AddUnitToRoom(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x000000014038EBE0
void UNITROOM_RefreshUnit(D2UnitStrc* pUnit);   // 0x000000014038EBF0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
int MONSTERS_IsDead(D2UnitStrc* pMonster);   // 0x00000001403AF150
void sub_0000000140424730(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nX, int nY);   // 0x0000000140424730
int ITEMS_GetGroundRemovalTime(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x000000014043CA60
void sub_000000014048F860(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048F860
int sub_0000000140492940(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140492940
void sub_0000000140542440(D2GameStrc* pGame, D2UnitStrc* pUnit, bool bArg);   // 0x0000000140542440
void MONSTER_SetVelocityAndPosition(D2GameStrc* pGame, D2UnitStrc* pMonster, int nX, int nY, int bUnusedSkipRoomUpdate);   // 0x00000001405425E0
[[noreturn]] void sub_00000001412E5278_exit(int nCode);      // 0x00000001412E5278
unsigned char DRLG_GetActNoFromLevelId(unsigned char nDataSet, int nLevelId);

// 0x000000014048EA70
void SUNIT_Restore(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
#line 1044 "D2Game\\src\\Unit\\SUnit.cpp"
    D2_ASSERT(pGame);
#line 1045 "D2Game\\src\\Unit\\SUnit.cpp"
    D2_ASSERT(pUnit);

    const unsigned char nAct = DRLG_GetActNoFromLevelId(pGame->nDataSet, DUNGEON_GetLevelIdFromRoom(pRoom));
    UNITS_SetDrlgAct(pUnit, nAct, pGame->tActs.get(nAct));
    UNITS_SetFlag(pUnit, 0x100, 0);

    switch (pUnit->dwUnitType)
    {
    case 0:
        sub_0000000140342BB0(sub_000000014034AE80(pUnit));
        UNITS_SetDynamicPath(pUnit, nullptr);
        sub_0000000140342C30(pRoom, nX, nY, pUnit, 0);
        sub_0000000140424730(pGame, pUnit, nX, nY);
        if (UNITS_GetUnitMode(pUnit) == 17 || UNITS_GetUnitMode(pUnit) == 0)
        {
            sub_0000000140342240(pUnit, 1);
            PATH_SetUnitCollisionPattern(pUnit, 5);
            PATH_SetFootprintCollisionMask(sub_000000014034AE80(pUnit), 0x8000);
        }
        break;

    case 1:
        sub_0000000140342BB0(sub_000000014034AE80(pUnit));
        UNITS_SetDynamicPath(pUnit, nullptr);
        sub_0000000140342C30(pRoom, nX, nY, pUnit, 0);
        MONSTER_SetVelocityAndPosition(pGame, pUnit, nX, nY, 0);
        if (sub_0000000140492940(pGame, pUnit))
        {
            sub_0000000140542440(pGame, pUnit, false);
        }
        else
        {
            sub_000000014048F860(pGame, pUnit);
        }

        if (MONSTERS_IsDead(pUnit))
        {
            sub_0000000140342240(pUnit, 1);
            PATH_SetUnitCollisionPattern(pUnit, 5);
            PATH_SetFootprintCollisionMask(sub_000000014034AE80(pUnit), 0x8000);
        }
        break;

    case 2:
    {
        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pGame->nDataSet, pUnit->dwClassId);
        UNITS_InitializeStaticPath(pUnit, pRoom, nX, nY);
        if (pObjectsTxtRecord->nHasCollision[(unsigned int)pUnit->dwAnimMode])
        {
            UNITS_BlockCollisionPath(pUnit, pRoom, nX, nY);
        }

        UNITROOM_AddUnitToRoom(pUnit, pRoom);
        break;
    }
    case 4:
        if (pUnit->dwAnimMode == 3)
        {
            UNITS_InitializeStaticPath(pUnit, pRoom, nX, nY);
            UNITS_BlockCollisionPath(pUnit, pRoom, nX, nY);
            UNITROOM_AddUnitToRoom(pUnit, pRoom);
            ITEMS_GetItemData(pUnit)->dwActionStamp = ITEMS_GetGroundRemovalTime(pGame, pUnit);
        }
        break;

    case 3:
        sub_0000000140342BB0(sub_000000014034AE80(pUnit));
        UNITS_SetDynamicPath(pUnit, nullptr);
        sub_0000000140342C30(pRoom, nX, nY, pUnit, 0);
        break;

    case 5:
        UNITS_InitializeStaticPath(pUnit, pRoom, nX, nY);
        UNITS_BlockCollisionPath(pUnit, pRoom, nX, nY);
        UNITROOM_AddUnitToRoom(pUnit, pRoom);
        break;

    default:
        if ([](...) -> bool
        {
#line 1122 "D2Game\\src\\Unit\\SUnit.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Illegal unit type\"", "Assertion Failed", "BC_ASSERT: 0" };
            return D2_ReportAssertMessage(&site, "Illegal unit type");
        }())
            __debugbreak();
        sub_00000001412E5278_exit(-1);
    }

    if (UNITS_GetRoom(pUnit))
    {
        UNITROOM_RefreshUnit(pUnit);
    }

    UNITS_SetRoomNeedsUpdate(pUnit, 1);
}
