// 0x0000000140462640  Source/D2Game/Missiles/MissMode.cpp
// A missile callback D2R added: the missile homes on the hit unit; when the source missile's data flags have 0x8 and
// the third unit carries state 216, that state list is handed to the missile (0x1403BF860) and the source missile
// updated (0x1403BA960).
struct D2UnitStrc;
struct D2StatListStrc;

struct D2MissileHomeArgStrc
{
    void* pUnk0x00;                                  // +0x00
    D2UnitStrc* pSourceMissile;                      // +0x08
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pStateUnit;                          // +0x18
};

struct D2MissileContextStrc
{
    D2UnitStrc* pMissile;                            // +0x00
};

void MISSILE_SetHomeType(D2UnitStrc* pMissile, D2UnitStrc* pTarget);   // 0x00000001403BE460
int MISSILE_GetDataField1C(D2UnitStrc* pMissile);   // 0x00000001403BB080
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
void sub_00000001403BF860(D2StatListStrc* pStatList, D2UnitStrc* pMissile);   // 0x00000001403BF860
void sub_00000001403BA960(D2UnitStrc* pMissile);   // 0x00000001403BA960

// 0x0000000140462640
void sub_0000000140462640(D2MissileHomeArgStrc* pArgs, D2MissileContextStrc* pContext)
{
    D2UnitStrc* pMissile = pContext->pMissile;
    MISSILE_SetHomeType(pMissile, pArgs->pTarget);
    if ((MISSILE_GetDataField1C(pArgs->pSourceMissile) & 8) && pArgs->pStateUnit)
    {
        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pArgs->pStateUnit, 216);
        if (pStatList)
        {
            sub_00000001403BF860(pStatList, pMissile);
            sub_00000001403BA960(pArgs->pSourceMissile);
        }
    }
}
