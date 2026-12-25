struct D2StatListStrc
{
    char pad00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    char pad24[0x44];
    D2StatListStrc* pPrevious;              // 0x68
    char pad70[0x20];
    D2StatListStrc* first;                  // 0x90
    D2StatListStrc* second;                 // 0x98
};
struct D2MissileDataStrc
{
    char pad00[0x1C];
    unsigned int dwHitState;                // 0x1C
    char pad20[8];
    int nTargetType;                        // 0x28
    int nTargetId;                          // 0x2C
};
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned int dwUnitId;                  // 0x08
    int mode;
    D2MissileDataStrc* pMissileData;        // 0x10
    char pad18[0x70];
    D2StatListStrc* stats;                  // 0x88
};

void sub_0000000140295740(D2StatListStrc* pStatList, D2UnitStrc* pUnit);   // 0x0000000140295740

inline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return nullptr;
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats || pStats->dwFlags >= 0)
        return nullptr;
    for (D2StatListStrc* pStatList = pStats->first; pStatList; pStatList = pStatList->pPrevious)
    {
        if (pStatList->nState == nState)
            return pStatList;
    }
    for (D2StatListStrc* pStatList = pStats->second; pStatList; pStatList = pStatList->pPrevious)
    {
        if (pStatList->nState == nState)
            return pStatList;
    }
    return nullptr;
}

inline unsigned int MISSILE_GetFlags(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->dwHitState;
}

inline void MISSILE_SetFlags(D2UnitStrc* pUnit, unsigned int dwHitState)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return;
    pData->dwHitState = dwHitState;
}

inline void MISSILE_SetTarget(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (!pUnit || pUnit->dwUnitType != 3 || !pUnit->pMissileData)
        return;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    pData->nTargetType = pTarget ? pTarget->dwUnitType : 0;
    if (pTarget)
        pData->nTargetId = pTarget->dwUnitId;
    else
        pData->nTargetId = -1;
}

struct TargetHold { D2UnitStrc* p; };
// Runs on each new missile: gives it its target and hands the old missile's effect on to it.
struct D2MissileSplitCapture
{
    D2UnitStrc* pMissile;                   // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pOwner;                     // 0x18
    inline void operator()(D2UnitStrc* const* ppMissile) const
{
        D2UnitStrc* const pNewMissile = *ppMissile;
        MISSILE_SetTarget(pNewMissile, pTarget);
        if (MISSILE_GetFlags(pMissile) & 8)
        {
            if (D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pOwner, 216))
            {
                sub_0000000140295740(pStatList, pNewMissile);
                MISSILE_SetFlags(pMissile, MISSILE_GetFlags(pMissile) & ~8u);
            }
        }
    }
    };
struct D2MissileSplitCallback
{
    void* pTable;                           // 0x00
    D2MissileSplitCapture tCapture;         // 0x08
};

// 0x00000001403AD710
void sub_00000001403AD710(D2MissileSplitCallback* pThis, D2UnitStrc* const* ppMissile)
{
    pThis->tCapture(ppMissile);
}
