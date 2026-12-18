// 0x00000001404592A0  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvDo14_GrimWard (1.14d 0x005AEF70). D2R passes the missile's cast id to the
// server do-function (0x140435490).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x5C];
    int nSubMissileFrame[3];                         // +0x5C
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000140435490(D2GameStrc* pGame, D2UnitStrc* pMissile, int nParam, int nSkillId, int nSkillLevel, int nCastId);   // 0x0000000140435490
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x00000001404592A0
int sub_00000001404592A0(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 1979 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pRecord)
    {
        return 2;
    }

    const int nParam = pRecord->nSubMissileFrame[0] < 1 ? 1 : pRecord->nSubMissileFrame[0];
    if (MISSILE_GetFramesElapsed(pMissile) % nParam)
    {
        return sub_0000000140463100(pGame, pMissile);
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    const int nLevel = sub_00000001403BB470(pMissile);
    if (nSkillId > 0 && nLevel > 0)
    {
        sub_0000000140435490(pGame, pMissile, pRecord->nSubMissileFrame[1], nSkillId, nLevel, GetUnitCastId(pMissile));
        return sub_0000000140463100(pGame, pMissile);
    }

    return 2;
}
