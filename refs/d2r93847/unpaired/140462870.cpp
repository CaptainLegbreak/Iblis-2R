// 0x0000000140462870  Source/D2Game/Missiles/MissMode.cpp
// A missile callback D2R added: when the missile's dwParam[0] is set and there is a hit unit, the missile stores that
// unit's type (0x1403BD8A0) and GUID (0x1403BDA20) as its target.
struct D2UnitStrc;

struct D2MissilesTxt
{
    char _unk0x00[0x5C];
    int dwParam[5];                                  // +0x5C
};

struct D2MissileHitArgStrc
{
    void* pUnk0x00;                                  // +0x00
    const D2MissilesTxt* pMissilesTxtRecord;         // +0x08
    D2UnitStrc* pTarget;                             // +0x10
};

struct D2MissileContextStrc
{
    D2UnitStrc* pMissile;                            // +0x00
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_00000001403BDA20(D2UnitStrc* pMissile, int nValue);   // 0x00000001403BDA20

// 0x0000000140462870
void sub_0000000140462870(D2MissileHitArgStrc* pArgs, D2MissileContextStrc* pContext)
{
    D2UnitStrc* pMissile = pContext->pMissile;
    if (pArgs->pMissilesTxtRecord->dwParam[0] && pArgs->pTarget)
    {
        sub_00000001403BD8A0(pMissile, UNITS_GetUnitType(pArgs->pTarget));
#line 7342 "D2Game\\src\\Missiles\\MissMode.cpp"
        sub_00000001403BDA20(pMissile, UNITS_GetUnitId(pArgs->pTarget, __FILE__, __LINE__));
    }
}
