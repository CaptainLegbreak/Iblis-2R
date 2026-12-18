// 0x00000001401AE780  Source/D2Client/Unit/Missile.cpp
// Client missile hit function 5 (missiles.txt pCltHitFunc), reused by D2R's echoingstrike: the hit is resolved by
// 0x1403BA560 with the missile's owner; results 0 and 1 end the missile.

struct D2UnitStrc;
struct D2MissilesTxt;

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nId);   // 0x0000000140166040
// iblis: differs the call zero-extends the data set again (movzx ecx, bl), so this caller sees an unsigned char parameter
D2UnitStrc* sub_000000014009A7B0(D2UnitStrc* pMissile);   // 0x000000014009A7B0
int sub_00000001403BA560(D2UnitStrc* pMissile, D2UnitStrc* pOwner, D2UnitStrc* pTarget);   // 0x00000001403BA560

// 0x00000001401AE780
int sub_00000001401AE780(D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pMissile);
#line 4422 "D2Client\\src\\Unit\\Missile.cpp"
    if (!DATATBLS_GetMissilesTxtRecord(nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__)))
    {
        return 1;
    }

    D2UnitStrc* pOwner = sub_000000014009A7B0(pMissile);
    const int nResult = sub_00000001403BA560(pMissile, pOwner, pTarget);
    switch (nResult)
    {
    case 0:
    case 1:
        return 0;
    }

    return 1;
}
