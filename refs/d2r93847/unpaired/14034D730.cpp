#include "D2Assert.h"

struct D2DrlgActStrc;
struct D2UnitStrc
{
    unsigned char pad0[0x18];
    unsigned char nAct;
    D2DrlgActStrc* pDrlgAct;
};

// 0x000000014034D730
void UNITS_SetDrlgAct(D2UnitStrc* pUnit, unsigned char nAct, D2DrlgActStrc* pAct)
{
#line 361 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    pUnit->nAct = nAct;
    pUnit->pDrlgAct = pAct;
}

