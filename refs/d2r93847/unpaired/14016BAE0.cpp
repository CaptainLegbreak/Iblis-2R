// 0x000000014016BAE0  Source/D2Client/Quest/ProgressionHelper.cpp
// D2R-only (progression helper): clears 0x14034EE20's flag on the unit when it is monster class 0x92.

struct D2UnitStrc;

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet); // 0x000000014034EE20

// 0x000000014016BAE0
void sub_000000014016BAE0(D2UnitStrc* pUnit)
{
#line 420 "D2Client\\src\\Quest\\ProgressionHelper.cpp"
    const short nClassId = (short)UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    if (0x92 == nClassId)
    {
        sub_000000014034EE20(pUnit, 0);
    }
}
