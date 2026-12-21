#include "D2Assert.h"
// Toggles an entry for the local player: when 0x140150340 accepts it, sends message 0x3C (the flag in the top bit)
// and applies it to the player's first or second list, stamping the player data with the current tick.

struct PlayerData_1401503B0
{
    char pad000[0x210];
    int nFirstTick;                     // 0x210
    int nSecondTick;                    // 0x214
};

struct Unit
{
    int type;                           // 0x00
    char pad04[0x0C];
    PlayerData_1401503B0* pPlayerData;  // 0x10
};

struct Settings_077F30
{
    char pad0[0x0C];
    int n0C;                            // 0x0C
    char pad10[0x08];
    float f18;                          // 0x18
};

struct Unit_140290290;
struct Unit_140290350;

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

int sub_0000000140150340(int id, int ownerId);   // 0x0000000140150340
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
void sub_00000001401488E0(unsigned char nMessage, int nArg, int nUnitId);   // 0x00000001401488E0
void sub_0000000140290290(Unit_140290290* pUnit, int nId, int nValue);   // 0x0000000140290290
void sub_0000000140290350(Unit_140290350* pUnit, int nId, int nValue);   // 0x0000000140290350

// 0x00000001401503B0
bool sub_00000001401503B0(int nId, bool bFirst, int nOwnerId)
{
    bool bResult = sub_0000000140150340(nId, nOwnerId) != 0;
    if (bResult)
    {
        Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        sub_00000001401488E0(0x3C, ((int)bFirst << 31) | nId, nOwnerId);
        D2_ASSERT(pPlayer);
        D2_ASSERT(pPlayer->type == 0);
        PlayerData_1401503B0* pPlayerData = pPlayer->pPlayerData;
        if (bFirst)
        {
            sub_0000000140290290((Unit_140290290*)pPlayer, nId, nOwnerId);
            if (pPlayerData)
                pPlayerData->nFirstTick = g_0000000141E11688->n0C;
        }
        else
        {
            sub_0000000140290350((Unit_140290350*)pPlayer, nId, nOwnerId);
            if (pPlayerData)
                pPlayerData->nSecondTick = g_0000000141E11688->n0C;
        }
    }
    return bResult;
}
