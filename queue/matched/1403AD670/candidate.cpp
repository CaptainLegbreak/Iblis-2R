struct Record_1400C5F30 { char pad00[0x5C]; int dwParam[5]; };
struct D2MissileDataStrc { char pad00[0x30]; int nTargetType; int nTargetId; };
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned int dwUnitId;                  // 0x08
    int mode;
    D2MissileDataStrc* pMissileData;        // 0x10
};

inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitId : -1;
}

inline int* MISSILE_GetTargetTypePtr(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return nullptr;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return nullptr;
    return &pData->nTargetType;
}
inline int* MISSILE_GetTargetIdPtr(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) == 3 && pUnit->pMissileData)
        return &pUnit->pMissileData->nTargetId;
    return nullptr;
}

inline void MISSILE_SetTargetType(D2UnitStrc* pUnit, int nType)
{
    if (int* pType = MISSILE_GetTargetTypePtr(pUnit))
        *pType = nType;
}
inline void MISSILE_SetTargetId(D2UnitStrc* pUnit, int nId)
{
    if (int* pId = MISSILE_GetTargetIdPtr(pUnit))
        *pId = nId;
}

inline void MISSILE_SetTarget(D2UnitStrc* pUnit, int nType, int nId) { MISSILE_SetTargetType(pUnit, nType); MISSILE_SetTargetId(pUnit, nId); }
struct D2MissileTargetCapture
{
    Record_1400C5F30* pRecord;              // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    inline void operator()(D2UnitStrc* const* ppMissile) const
    {
        D2UnitStrc* pMissile = *ppMissile;
        if (pRecord->dwParam[0] && pTarget)
        {
            MISSILE_SetTargetType(pMissile, UNITS_GetUnitType(pTarget));
            MISSILE_SetTargetId(pMissile, UNITS_GetUnitId(pTarget));
        }
    }
};
struct D2MissileTargetCallback
{
    void* pTable;                           // 0x00
    D2MissileTargetCapture tCapture;        // 0x08
};

// The callback's call: gives a new missile its target when the missile's first parameter asks for it.
// 0x00000001403AD670
void sub_00000001403AD670(D2MissileTargetCallback* pThis, D2UnitStrc* const* ppMissile)
{
    pThis->tCapture(ppMissile);
}
