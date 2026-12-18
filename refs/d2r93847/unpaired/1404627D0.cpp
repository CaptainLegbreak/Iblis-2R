// 0x00000001404627D0  Source/D2Game/Missiles/MissMode.cpp
// A missile callback D2R added: like 0x140462760 (remember the hit unit, optionally home on and store the next
// target), and it counts the call in the caller's counter.
struct D2UnitStrc;

struct D2MissileRetargetCountArgStrc
{
    void* pUnk0x00;                                  // +0x00
    D2UnitStrc* pHitUnit;                            // +0x08
    bool bRetarget;                                  // +0x10
    D2UnitStrc* pTarget;                             // +0x18
    int* pCount;                                     // +0x20
};

struct D2MissileContextStrc
{
    D2UnitStrc* pMissile;                            // +0x00
};

void sub_00000001403BD580(D2UnitStrc* pMissile, D2UnitStrc* pUnit);   // 0x00000001403BD580
void MISSILE_SetHomeType(D2UnitStrc* pMissile, D2UnitStrc* pTarget);   // 0x00000001403BE460
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_00000001403BDA20(D2UnitStrc* pMissile, int nValue);   // 0x00000001403BDA20

// 0x00000001404627D0
void sub_00000001404627D0(D2MissileRetargetCountArgStrc* pArgs, D2MissileContextStrc* pContext)
{
    D2UnitStrc* pMissile = pContext->pMissile;
    sub_00000001403BD580(pMissile, pArgs->pHitUnit);
    if (pArgs->bRetarget)
    {
        MISSILE_SetHomeType(pMissile, pArgs->pTarget);
        sub_00000001403BD8A0(pMissile, UNITS_GetUnitType(pArgs->pTarget));
#line 7472 "D2Game\\src\\Missiles\\MissMode.cpp"
        sub_00000001403BDA20(pMissile, UNITS_GetUnitId(pArgs->pTarget, __FILE__, __LINE__));
    }

    ++*pArgs->pCount;
}
