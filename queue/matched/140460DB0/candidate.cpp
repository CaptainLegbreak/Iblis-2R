struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    char unk010[0xE8 - 0x10];
    int nOwnerType;                        // 0x0E8
    int nOwnerId;                        // 0x0EC
    char unk0F0[0x124 - 0xF0];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;                  // 0x128
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x1C4 - 0xC0];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x44 - 0x04];
    int dwAiParam[3];                       // 0x44
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x38 - 0x30];
    unsigned char nDifficulty;              // 0x38
};
struct Search_140460DB0
{
    char unk00[0x20];
    int nRange;                             // 0x20
    char unk24[0x68 - 0x24];
};
D2UnitStrc* sub_000000014032BC80(D2GameStrc*,int,int);   // 0x000000014032BC80
D2UnitStrc* sub_00000001403BC5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x00000001403BC5D0
// iblis: differs the unit that was found comes back in rax and is used here
int sub_0000000140460A00(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pContext);   // 0x0000000140460A00
void sub_0000000140460BD0(D2UnitStrc* pFound, D2UnitStrc* pUnit);   // 0x0000000140460BD0
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0

inline D2UnitStrc* GetOwner_140460DB0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}
inline bool UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit) return true; if (pUnit->dwFlags & 0x10000)
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0xC;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

// A monster that lost its master looks for another one near and goes over to it.
// 0x0000000140460DB0
void sub_0000000140460DB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pTick)
{
    D2UnitStrc* pTarget = pTick->pTarget;
    D2MonStatsTxt* pRecord = pTick->pMonstatsTxt;
    D2UnitStrc* pOwner = GetOwner_140460DB0(pGame, pUnit);
    const unsigned char nDifficulty = pTick->nDifficulty;
    if (UNITS_IsDead(pOwner) && pTarget)
    {
        Search_140460DB0 tSearch;
        tSearch.nRange = 400;
        D2UnitStrc* pFound = sub_00000001403BC5D0(pGame, pUnit, &tSearch, sub_0000000140460A00, 1);
        if (pFound)
        {
            sub_0000000140460BD0(pFound, pUnit);
            sub_00000001403D47E0(pGame, pUnit, pRecord->wAiParam[0][nDifficulty]);
        }
    }
    sub_00000001403D47E0(pGame, pUnit, pRecord->wAiParam[0][nDifficulty]);
}
