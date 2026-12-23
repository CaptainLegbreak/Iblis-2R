struct D2GameStrc;
struct AiControl_140379B10
{
    char pad00[0x60];
    D2GameStrc* pGame;                          // 0x60
    int nOwnerId;                               // 0x68
    int nOwnerType;                             // 0x6C
};
struct D2MonsterDataStrc
{
    char pad00[0x38];
    AiControl_140379B10* pAiControl;            // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                             // 0x00
    char pad04[0x0C];
    D2MonsterDataStrc* pMonsterData;            // 0x10
    char pad18[0xD0];
    int nOwnerType;                             // 0xE8
    int nOwnerId;                               // 0xEC
    char padF0[0x34];
    unsigned int dwFlagEx;                      // 0x124
    unsigned int secondaryFlags;                    // 0x128
};
struct Node_14037EA50
{
    unsigned nUnitId;                           // 0x00
    unsigned int dwFlags;                       // 0x04
};

D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
Node_14037EA50* sub_000000014037EA50(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x000000014037EA50
int sub_0000000140256520(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x0000000140256520

inline D2UnitStrc* GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
    {
        AiControl_140379B10* pAi = pUnit->pMonsterData->pAiControl;
        if (pAi && pAi->pGame)
            return sub_00000001403772D0(pAi->pGame, pAi->nOwnerType, pAi->nOwnerId);
    }
    return nullptr;
}

inline D2UnitStrc* TopOwner(D2UnitStrc* pUnit)
{
    D2UnitStrc* pResult = pUnit;
    while (D2UnitStrc* pOwner = GetMinionOwner(pUnit))
    {
        if (pOwner == pUnit)
            break;
        pUnit = pOwner;
        pResult = pOwner;
    }
    return pResult;
}
inline D2UnitStrc* TopOwner2(D2UnitStrc* pUnit)
{
    D2UnitStrc* pLast = pUnit;
    D2UnitStrc* pOwner = GetMinionOwner(pUnit);
    while (pOwner && pOwner != pLast)
    {
        pLast = pOwner;
        pOwner = GetMinionOwner(pLast);
    }
    return pLast;
}
// Whether the first unit (or whoever controls it) may attack the second one's master.
// 0x0000000140379B10
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, bool bCheckHostile)
{
    D2UnitStrc* pTop = pDefender;
    if (pAttacker)
    {
        if (pAttacker->dwUnitType == 1)
        {
            D2UnitStrc* pOwner = GetMinionOwner(pAttacker);
            if (pOwner)
                pAttacker = pOwner;
        }
        else if (pAttacker->dwUnitType == 3)
        {
            if (pAttacker->secondaryFlags & 0x400)
            {
                D2UnitStrc* pOwner = sub_00000001403772D0(pGame, pAttacker->nOwnerType, pAttacker->nOwnerId);
                if (pOwner)
                    pAttacker = pOwner;
            }
        }
    }
    while (D2UnitStrc* pOwner = GetMinionOwner(pDefender))
    {
        if (pOwner == pDefender)
            break;
        pDefender = pOwner;
        pTop = pOwner;
    }
    pDefender = pTop;
    if (pAttacker == pDefender)
        return 0;
    int nResult;
    if (bCheckHostile && pAttacker && pAttacker->dwUnitType == 0 && pDefender && pDefender->dwUnitType == 0)
    {
        Node_14037EA50* pNode = sub_000000014037EA50(pAttacker, pDefender);
        return pNode ? pNode->dwFlags & 8 : 0;
    }
    return sub_0000000140256520(pAttacker, pDefender) == 0;
}
