// Adapted from Iblis-Codex LEVEL_WarpUnit (1.14d, Source/D2Game/Game/Level.cpp) and D2MOO (MIT). D2R keeps the acts
// in a blz::vector.
#include "D2Assert.h"

typedef unsigned long long Size;

struct D2UnitStrc;
struct D2ClientStrc;
struct D2ActiveRoomStrc;
struct D2DrlgActStrc;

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

D2ActiveRoomStrc* DUNGEON_FindActSpawnLocationEx(unsigned char nDataSet, D2DrlgActStrc* pAct, int nLevelId, int nTileIndex, int* pX, int* pY, int nUnitSize);   // 0x00000001402EF8B0
// iblis: differs the caller passes the game's data-set byte in ecx (movzx ecx, [rbx+0x106]), not a pointer
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_000000014034B580(D2UnitStrc* pUnit);   // 0x000000014034B580
unsigned char sub_0000000140484BF0(D2ClientStrc* pClient);   // 0x0000000140484BF0
void sub_0000000140487D20(D2GameStrc* pGame, D2ClientStrc* pClient, int nDestinationLevelId, int nTileCalc);   // 0x0000000140487D20
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
int SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int a6, int a7);   // 0x0000000140491CA0
void sub_0000000140502D00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCurrentLevelId, int nDestLevelId);   // 0x0000000140502D00
unsigned char DRLG_GetActNoFromLevelId(unsigned char nDataSet, int nLevelId);

// 0x0000000140488180
void sub_0000000140488180(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nDestinationLevelId, int nTileCalc)
{
#line 512 "D2Game\\src\\Game\\Level.cpp"
    D2_ASSERT(pGame);
    const unsigned char nDestinationAct = DRLG_GetActNoFromLevelId(pGame->nDataSet, nDestinationLevelId);
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
#line 517 "D2Game\\src\\Game\\Level.cpp"
    D2_ASSERT(pClient);

    int nSourceLevelId = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (pRoom)
    {
        nSourceLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    }

    if (nDestinationAct != sub_0000000140484BF0(pClient))
    {
        sub_0000000140502D00(pGame, pPlayer, nSourceLevelId, nDestinationLevelId);
        sub_0000000140487D20(pGame, pClient, nDestinationLevelId, nTileCalc);
        return;
    }

    int nX;
    int nY;
    const int nUnitSize = sub_000000014034B580(pPlayer);
    D2ActiveRoomStrc* pSpawnRoom = DUNGEON_FindActSpawnLocationEx(pGame->nDataSet, pGame->tActs.get(nDestinationAct), nDestinationLevelId, nTileCalc, &nX, &nY, nUnitSize);
    if (pSpawnRoom)
    {
        SUNIT_TeleportUnit(pGame, pPlayer, pSpawnRoom, nX, nY, 0, 0);
    }
}
