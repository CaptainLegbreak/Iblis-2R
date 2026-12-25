#include "D2Assert.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
struct Level_1400DE130 { char pad000[0x1F8]; int nLevelId; };   // 0x1F8
struct RoomEx_1400DE130 { char pad00[0x90]; Level_1400DE130* pLevel; };   // 0x90
struct D2ActiveRoomStrc { char pad00[0x18]; RoomEx_1400DE130* pRoomEx; };   // 0x18
struct PlayerData_1400DE130 { char pad000[0x1C8]; int a1C8[4]; };   // 0x1C8
struct D2UnitStrc
{
    int type;                               // 0x000
    int classId;                            // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    PlayerData_1400DE130* pPlayerData;      // 0x010
    char pad018[0x1BD - 0x018];
    unsigned char version;                  // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C79061;   // 0x0000000141C79061
extern int g_0000000141C79064;   // 0x0000000141C79064
extern int g_0000000141C79078;   // 0x0000000141C79078
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern int g_0000000141DE30D8;   // 0x0000000141DE30D8
extern unsigned int g_0000000141DE40F8;   // 0x0000000141DE40F8
extern char g_0000000141DD23AA;   // 0x0000000141DD23AA
D2UnitStrc* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned char DATATBLS_GetActFromLevel(unsigned char nVersion, int nLevelId);   // 0x0000000140212520
void sub_00000001400C92F0(int nMode);   // 0x00000001400C92F0

static __forceinline unsigned char UNITS_GetVersion(const D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->version; }
static __forceinline int DUNGEON_GetLevelId(D2ActiveRoomStrc* pRoom) { if (!pRoom) return 0; return pRoom->pRoomEx->pLevel->nLevelId; }
static __forceinline D2ActiveRoomStrc* GetPlayerRoom()
{
    D2UnitStrc* const pPlayer = sub_000000014006B290(g_PlayerIndex);
    return pPlayer ? UNITS_GetRoom(pPlayer) : nullptr;
}
static __forceinline unsigned char GetPlayerAct()
{
    D2ActiveRoomStrc* const pRoom = GetPlayerRoom();
    if (pRoom)
    {
        const int nLevelId = DUNGEON_GetLevelId(pRoom);
        return DATATBLS_GetActFromLevel(UNITS_GetVersion(sub_000000014006B290(g_PlayerIndex)), nLevelId);
    }
    D2_ASSERT(false);
    return 0;
}
static __forceinline bool IsFullScreen() { return g_0000000141DEF328 < 1.0f; }
static __forceinline void SetMode(int nMode)
{
    nMode = nMode == 0 && IsFullScreen() ? 0 : 1;
    if (g_0000000141DE30D8 || GetTickCount() >= g_0000000141DE40F8 + 600)
    {
        sub_00000001400C92F0(nMode);
        g_0000000141DE40F8 = GetTickCount();
    }
}
static __forceinline void ResetMode(unsigned char nAct)
{
    g_0000000141DE30D8 = 1;
    SetMode(0);
    SetMode(1);
    g_0000000141DE30D8 = 0;
}
static __forceinline void PLAYER_ResetClicks(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->type != 0)
        return;
    if (!pUnit->pPlayerData)
        return;
    pUnit->pPlayerData->a1C8[0] = 0;
    pUnit->pPlayerData->a1C8[1] = 0;
    pUnit->pPlayerData->a1C8[2] = 0;
    pUnit->pPlayerData->a1C8[3] = 0;
}

// The packet that ends the loading of an act.
// 0x00000001400DE130
void sub_00000001400DE130(const void* pPacket)
{
    if (g_0000000141C79061)
        return;
    g_0000000141C79064 = 1;
    g_0000000141C79078 = 0;
    ResetMode(GetPlayerAct());
    PLAYER_ResetClicks(sub_000000014006B290(g_PlayerIndex));
    g_0000000141DD23AA = 1;
}
