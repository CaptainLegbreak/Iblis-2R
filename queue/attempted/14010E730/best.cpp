#include <new>
struct Object140107760;
struct Unit_140067500;
struct D2UnitStrc;
struct MissileData_14010E730
{
    char pad00[0x10];
    short nTotalFrames;                     // 0x10
    float fFrames;                          // 0x14
    int nLeftFrames;                        // 0x18
};
struct Unit
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                               // 0x0C
    MissileData_14010E730* pMissileData;     // 0x10
};
struct MissileMode_14010E730
{
    int nCollisionMask;
    int unk4[3];
};
extern MissileMode_14010E730 g_00000001418F7828[];   // 0x00000001418F7828
extern void* g_0000000141630518[];   // 0x0000000141630518
struct D2MissileHitCallback
{
    union { unsigned char bHeap : 1; unsigned long long nValue; } tTable;
    void* aStorage[4];

    D2MissileHitCallback(D2UnitStrc* pOwner)
    {
        new (aStorage) (D2UnitStrc*)(pOwner);
        tTable.nValue = reinterpret_cast<unsigned long long>(g_0000000141630518);
    }
    D2MissileHitCallback(const D2MissileHitCallback& tOther);
    ~D2MissileHitCallback() {}
};
Unit* sub_0000000140067500(Unit_140067500* pUnit);   // 0x0000000140067500
bool sub_0000000140290D20(D2UnitStrc* pMissile, int nCollisionMask, D2MissileHitCallback tCallback, D2UnitStrc* pOwner);   // 0x0000000140290D20
Unit* sub_000000014010E380(Unit* unit);   // 0x000000014010E380
void sub_0000000140246AF0(Unit* unit, Unit* other);   // 0x0000000140246AF0
extern "C" float ceilf(float);
void MISSILE_CltDoCommon(Object140107760*,float);   // 0x000000014010EBA0

inline int GetFrames_14010E730(Unit* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    MissileData_14010E730* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nTotalFrames - static_cast<int>(ceilf(pData->fFrames / 32.0f));
}
inline void SetLeftFrames_14010E730(Unit* pUnit, int nFrames)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return;
    MissileData_14010E730* pData = pUnit->pMissileData;
    if (!pData)
        return;
    pData->nLeftFrames = nFrames;
}

// Moves a missile on: finds what it hits, counts its frames and draws it.
// 0x000000014010E730
void sub_000000014010E730(Unit* pMissile, float fTime)
{
    D2UnitStrc* pOwner = reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(pMissile)));
    const int nMode = pMissile ? pMissile->mode : 0;
    sub_0000000140290D20(reinterpret_cast<D2UnitStrc*>(pMissile), g_00000001418F7828[nMode].nCollisionMask, pOwner, pOwner);
    Unit* pTarget = sub_000000014010E380(pMissile);
    if (pTarget)
        sub_0000000140246AF0(pMissile, pTarget);
    SetLeftFrames_14010E730(pMissile, GetFrames_14010E730(pMissile));
    MISSILE_CltDoCommon(reinterpret_cast<Object140107760*>(pMissile), fTime);
}
