// 0x00000001401BBEA0  Source/D2Client/Unit/Missile.cpp
// MISSILE_InitMotion, after Iblis-Codex (Source/D2Client/UNIT/Missile.cpp, 1.14d 0x004CE4B0): sets the missile's two
// motion vectors from its client params and its total and current frames to their quotient. D2R reads the record
// through the data set and class id (line 1577) instead of the global table.

struct D2UnitStrc;

struct D2MissilesTxt
{
    char _unk0x00[0x7C];
    int dwCltParam[2];                               // +0x7C
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nId);   // 0x0000000140166040
// iblis: differs the call zero-extends the data set again (movzx ecx, bl), so this caller sees an unsigned char parameter
void sub_00000001401B8500(D2UnitStrc* pMissile);   // 0x00000001401B8500
void sub_0000000140193A80(D2UnitStrc* pUnit, int nX, int nY, int nZ);   // 0x0000000140193A80
void sub_0000000140193AD0(D2UnitStrc* pUnit, int nX, int nY, int nZ, int bFlag);   // 0x0000000140193AD0
void sub_00000001403BDBC0(D2UnitStrc* pMissile, int nFrames);   // 0x00000001403BDBC0
void sub_00000001403BD450(D2UnitStrc* pMissile, int nFrame);   // 0x00000001403BD450

// 0x00000001401BBEA0
void MISSILE_InitMotion(D2UnitStrc* pMissile)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pMissile);
#line 1577 "D2Client\\src\\Unit\\Missile.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        sub_00000001401B8500(pMissile);
        return;
    }

    if (pMissilesTxtRecord->dwCltParam[1] > 0)
    {
        sub_0000000140193A80(pMissile, 0, 0, pMissilesTxtRecord->dwCltParam[0]);
        sub_0000000140193AD0(pMissile, 0, 0, -pMissilesTxtRecord->dwCltParam[1], 1);
        const int nFrames = pMissilesTxtRecord->dwCltParam[0] / pMissilesTxtRecord->dwCltParam[1];
        sub_00000001403BDBC0(pMissile, nFrames);
        sub_00000001403BD450(pMissile, nFrames);
    }
}
