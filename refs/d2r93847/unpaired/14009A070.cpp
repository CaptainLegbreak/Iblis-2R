// Adapted from Iblis-Codex CUNIT_FindRoomBySubtile (1.14d 0x00465420, Source/D2Client/UNIT/CUnit.cpp).
// D2R reads the player through a getter, prints pointers with %p and reports the message through a
// verification whose lambda captures the buffer; the failure path goes on and returns the null room.
#include "D2Assert.h"

bool D2_ReportAssertMessage(D2AssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50

struct D2ActiveRoomStrc;
struct D2DrlgActStrc;
struct D2UnitStrc;

extern D2DrlgActStrc* gpGlobal_007A0634;   // 0x0000000142A233B0

int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
D2ActiveRoomStrc* DUNGEON_FindRoomBySubtileCoordinates(D2DrlgActStrc* pAct, int nX, int nY);   // 0x00000001402EF720
int SStrPrintf(char* szDest, unsigned long long nMaxCount, const char* szFormat, ...);   // 0x000000014123E050

// 0x000000014009A070
D2ActiveRoomStrc* CUNIT_FindRoomBySubtile(int nX, int nY)
{
    char szTemp[0x200];
    D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
    D2ActiveRoomStrc* pRoom = 0;
    D2ActiveRoomStrc* pFound = 0;
    if (!nX && !nY)
        return 0;

    if (pPlayer)
    {
        pRoom = UNITS_GetRoom(pPlayer);
        pFound = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    }

    if (!pFound)
    {
        pFound = DUNGEON_FindRoomBySubtileCoordinates(gpGlobal_007A0634, nX, nY);
        if (!pFound)
        {
            SStrPrintf(szTemp, sizeof(szTemp), "Unable to find room for unit...  hControlUnit:%p  hUnitRoom:%p  ghAct:%p  nX:%d  nY:%d", pPlayer, pRoom, gpGlobal_007A0634, nX, nY);
            if ([&szTemp](...) -> bool {
#line 380 "D2Client\\src\\Unit\\CUnit.cpp"
                static D2AssertSite site = { __FILE__, __LINE__, "szTemp", "Verification Failed" };
                return D2_ReportAssertMessage(&site, szTemp); }())
                __debugbreak();
        }
    }
    return pFound;
}
