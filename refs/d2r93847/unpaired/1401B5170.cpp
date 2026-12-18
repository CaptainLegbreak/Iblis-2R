// 0x00000001401B5170  Source/D2Client/Unit/Missile.cpp
// D2R-only client missile do function 75 (missiles.txt pCltDoFunc), used by echoingstrike; the client twin of
// server do 44 (0x140457A10): every n-th frame (the record's +0x15D byte, at least 1) a missile with flag 4
// re-aims its path at its owner, then it moves as client do 1 does. Without a record it runs 0x1401B8500.

struct D2UnitStrc;
struct D2DynamicPathStrc;

struct D2MissilesTxt
{
    char _unk0x00[0x15D];
    unsigned char n15D;                              // +0x15D
};

// d2match: context Max
template <typename T> __forceinline const T& Max(const T& a, const T& b) { return (a < b) ? b : a; }

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nId);   // 0x0000000140166040
// iblis: differs this caller zero-extends the data set again (movzx ecx, bl), so it sees an unsigned char parameter
void sub_00000001401B8500(D2UnitStrc* pMissile);   // 0x00000001401B8500
int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2UnitStrc* sub_000000014009A7B0(D2UnitStrc* pMissile);   // 0x000000014009A7B0
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
void PATH_SetTargetUnit(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit);   // 0x0000000140342920
void sub_0000000140340E70(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nParam1, int nParam2);   // 0x0000000140340E70
void sub_00000001403BD340(D2UnitStrc* pMissile);   // 0x00000001403BD340
void sub_00000001401B5380(D2UnitStrc* pMissile, float fFrames);   // 0x00000001401B5380

// 0x00000001401B5170
void sub_00000001401B5170(D2UnitStrc* pMissile, float fFrames)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pMissile);
#line 7593 "D2Client\\src\\Unit\\Missile.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        sub_00000001401B8500(pMissile);
        return;
    }

    if (pMissile && (sub_00000001403BC0A0(pMissile) & 4))
    {
        D2DynamicPathStrc* pPath = sub_000000014034AE80(pMissile);
        if (pPath)
        {
            D2UnitStrc* pOwner = sub_000000014009A7B0(pMissile);
            if (pOwner)
            {
                const unsigned int nRate = pMissilesTxtRecord->n15D;
                if (MISSILE_GetFramesElapsed(pMissile) % static_cast<int>(Max<unsigned int>(nRate, 1)) == 0)
                {
                    PATH_SetTargetUnit(pPath, pOwner);
                    sub_0000000140340E70(pPath, pMissile, 0, 1);
                }
            }
        }
    }

    sub_00000001403BD340(pMissile);
    sub_00000001401B5380(pMissile, fFrames);
}
