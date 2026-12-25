struct D2UnitStrc;
struct MissileData_140111570
{
    char pad00[6];
    short nRange;                           // 0x06
    char pad08[0x20];
    int nTargetType;                        // 0x28
    int nTargetId;                          // 0x2C
};
struct Unit
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                           // 0x08
    int mode;                               // 0x0C
    MissileData_140111570* pMissileData;     // 0x10
};
struct Search_140193010
{
    void* pFound;                           // 0x00
    int nIndex;                             // 0x08
    void* pFallback;                        // 0x10
    int nKeyA;                              // 0x18
    int nKeyB;                              // 0x1C
    int nCount;                             // 0x20
};
int sub_00000001401819F0(void* pItem, Search_140193010* pSearch);   // 0x00000001401819F0
// iblis: differs the walker hands the visitor this search record as its context, typed here for the call site
void sub_0000000140181660(void* pRoot, int nA, int nB, int nMode, int nTag, int (*pfnVisit)(void*, Search_140193010*), Search_140193010* pSearch, int nFlags);   // 0x0000000140181660
Unit* sub_000000014010E380(Unit* unit);   // 0x000000014010E380
int sub_0000000140236BE0(D2UnitStrc* pUnit);   // 0x0000000140236BE0
int sub_0000000140236C40(D2UnitStrc* pUnit);   // 0x0000000140236C40
void sub_0000000140246AF0(Unit* unit, Unit* other);   // 0x0000000140246AF0

inline int GetRange_140111570(Unit* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3 || !pUnit->pMissileData)
        return 0;
    return pUnit->pMissileData->nRange;
}
inline void* FindTarget_140111570(void* pRoot, int nX, int nY, int nRange)
{
    Search_140193010 tSearch;
    tSearch.pFound = nullptr;
    tSearch.nIndex = -1;
    tSearch.pFallback = nullptr;
    tSearch.nKeyA = -1;
    tSearch.nKeyB = -1;
    tSearch.nCount = 0;
    sub_0000000140181660(pRoot, nX, nY, nRange, 0xA283, sub_00000001401819F0, &tSearch, 0);
    tSearch.pFound = !tSearch.pFound ? tSearch.pFallback : tSearch.pFound;
    return tSearch.pFound;
}
inline void SetTarget_140111570(Unit* pUnit, Unit* pTarget)
{
    if (!pUnit || pUnit->dwUnitType != 3 || !pUnit->pMissileData)
        return;
    MissileData_140111570* pData = pUnit->pMissileData;
    pData->nTargetType = pTarget->dwUnitType;
    pData->nTargetId = pTarget->id;
}
struct Callable
{
    void** pVtbl;                           // 0x00
    void* pCapture;                         // 0x08
};

// The callable that gives a missile its target: the one it has, or else the nearest to it.
// 0x0000000140111570
bool sub_0000000140111570(const Callable* pThis, Unit* const& tMissile)
{
    Unit* pMissile = tMissile;
    if (sub_000000014010E380(pMissile))
        return true;
    const int nX = sub_0000000140236BE0(reinterpret_cast<D2UnitStrc*>(pMissile));
    const int nY = sub_0000000140236C40(reinterpret_cast<D2UnitStrc*>(pMissile));
    Unit* pTarget = static_cast<Unit*>(FindTarget_140111570(pThis->pCapture, nX, nY, GetRange_140111570(pMissile)));
    if (pTarget)
    {
        SetTarget_140111570(pMissile, pTarget);
        sub_0000000140246AF0(pMissile, pTarget);
        return true;
    }
    return false;
}
