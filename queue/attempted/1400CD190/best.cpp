// 0x00000001400CD190  send the move/use request for a unit and remember it on the player
#include <intrin.h>

struct PlayerData_1400CD190
{
    char pad000[0x1C8];
    int bPending;                           // 0x1C8
    int nSkill;                             // 0x1CC
    int nX;                                 // 0x1D0
    int nY;                                 // 0x1D4
    char pad1D8[8];
    int n1E0;                               // 0x1E0
};

struct Unit_1400F1060
{
    int nType;                              // 0x00
    char pad04[0x08];
    int nMode;                              // 0x0C
    PlayerData_1400CD190* pPlayerData;      // 0x10
};

void sub_00000001400CC580(int nArg, Unit_1400F1060* pUnit, int nX, int nY);                  // 0x00000001400CC580

extern int g_0000000141EC15F4;   // 0x0000000141EC15F4
extern int g_0000000141EC1670;   // 0x0000000141EC1670
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern char g_0000000141EBE5C7;   // 0x0000000141EBE5C7
extern int g_0000000141EC164C;   // 0x0000000141EC164C

struct Flags_1400CD190
{
    bool b0;
    bool b1;
};

static inline Flags_1400CD190 GetFlags_1400CD190()
{
    Flags_1400CD190 tFlags = {};
    if (g_0000000141EC15F4)
        tFlags.b1 = true;
    if (g_0000000141EC1670 && (g_0000000141EBE4B7 || !g_0000000141EBE5C7))
        tFlags.b1 = true;
    if (g_0000000141EC164C)
        tFlags.b0 = true;
    return tFlags;
}

static inline unsigned int GetId_1400CD190(Flags_1400CD190 tFlags)
{
    unsigned int nId;
    if (tFlags.b1)
    {
        volatile unsigned int nSeed = 0xF8D232CF;
        nId = nSeed;
        nId ^= 0xEF3A97D2;
        nId += 0x5E856792;
        nId = _rotl(nId, 5);
        nId += 0x3A3E6A12;
        nId = _rotl(nId, 7);
    }
    else
    {
        volatile unsigned int nSeed = 0x18547EC7;
        nId = nSeed;
        nId += 0x3A4E0703;
        nId ^= 0x92D2203F;
        nId += 0x408F5A0B;
        nId = _rotl(nId, 13);
        nId = _rotr(nId, 4);
    }
    return nId;
}

static inline bool IsAlive_1400CD190(Unit_1400F1060* pUnit)
{
    return pUnit->nMode != 1 && pUnit->nMode != 5;
}
static inline bool IsAlive2_1400CD190(int nMode)
{
    switch (nMode)
    {
    case 1:
    case 5:
        return false;
    }
    return true;
}

// 0x00000001400CD190
void sub_00000001400CD190(Unit_1400F1060* pUnit, int nSkill, int nX, int nY)
{
    sub_00000001400CC580(GetId_1400CD190(GetFlags_1400CD190()), pUnit, nX, nY);

    if (pUnit && IsAlive2_1400CD190(pUnit->nMode) && pUnit->nType == 0 && pUnit->pPlayerData)
    {
        pUnit->pPlayerData->bPending = 1;
        pUnit->pPlayerData->nSkill = nSkill;
        pUnit->pPlayerData->nX = nX;
        pUnit->pPlayerData->nY = nY;
        pUnit->pPlayerData->n1E0 = 0;
    }
}
