// 0x00000001401B5280  Source/D2Client/Unit/Missile.cpp
// Client missile hit function 65 (missiles.txt pCltHitFunc), used by miasmachains: the chain homes on the unit it hit.

struct D2UnitStrc;

void MISSILE_SetHomeType(D2UnitStrc* pMissile, D2UnitStrc* pTarget);   // 0x00000001403BE460

// 0x00000001401B5280
int sub_00000001401B5280(D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    if (pMissile && pTarget)
    {
        MISSILE_SetHomeType(pMissile, pTarget);
    }
    return 1;
}
