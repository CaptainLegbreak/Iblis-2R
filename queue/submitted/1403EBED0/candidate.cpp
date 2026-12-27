#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0xA6];
    unsigned short nSoundId;                // 0x0B2
    char p0B4[0x4];
    D2UnitStrc* pSoundSync;                 // 0x0B8
    char p0C0[0x64];
    unsigned int dwFlagEx;                  // 0x124
};
struct D2QuestArgStrc
{
    char p000[0x10];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
};
struct D2Act3Quest1Strc
{
    char p000[0xC];
    unsigned char bPlaySound;               // 0x00C
    char p00D[0x3];
    int nPlayerGUID;                        // 0x010
};
struct D2QuestDataStrc
{
    char p000[0x20];
    D2Act3Quest1Strc tEx;                   // 0x020
};

void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

__forceinline void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pSync)
{
    D2_ASSERT(pUnit);
    pUnit->nSoundId = nSoundId;
    pUnit->pSoundSync = pSync;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

// The player who talked to the NPC 254 stops talking: every class but the druid and the assassin says its line once.
// 0x00000001403EBED0
void sub_00000001403EBED0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    if (nNpcId == 254)
    {
        D2Act3Quest1Strc* pEx = &pQuestData->tEx;
        if (pEx->bPlaySound == 1 && UNITS_GetUnitId(pQuestArg->pPlayer) == pEx->nPlayerGUID)
        {
            const int nClassId = UNITS_GetClassId(pQuestArg->pPlayer);
            if (nClassId != 6 && nClassId != 5)
                SUNIT_AttachSound(pQuestArg->pPlayer, 74, pQuestArg->pPlayer);
            pEx->bPlaySound = 0;
        }
    }
}
