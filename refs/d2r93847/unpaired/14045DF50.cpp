// 0x000000014045DF50  Source/D2Game/Missiles/MissMode.cpp
// Server missile hit function 11 (missiles.txt pSrvHitFunc), used by D2R's abysscenter: creates each of the
// record's four sub-missiles (+0x46, ids above 0) at the missile with its owner, skill, level and cast id
// (D2MissileStrc as in the verified 0x140522CD0); with the record's +0x70 set each one hits the target at once.

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x46];
    short wSubMissile[4];                            // +0x46
    char _unk0x4E[0x22];
    int n70;                                         // +0x70
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    unsigned char pad0044[0x24];
    int nCastId;
    unsigned char pad006c[0x2c];
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
D2UnitStrc* sub_0000000140490300_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*); // 0x00000001405371A0
void sub_00000001404639A0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, int nParam);   // 0x00000001404639A0

// 0x000000014045DF50
int sub_000000014045DF50(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
#line 4095 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (pMissilesTxtRecord)
    {
        D2MissileStrc missileParams = {};
        missileParams.pOwner = sub_0000000140490300_GetOwner(pGame, pMissile);
        missileParams.pOrigin = pMissile;
        missileParams.nSkill = sub_00000001403BC450(pMissile);
        missileParams.nSkillLevel = sub_00000001403BB470(pMissile);
        missileParams.nCastId = GetUnitCastId(pMissile);
        for (int i = 0; i < 4; ++i)
        {
            const short nSubMissile = pMissilesTxtRecord->wSubMissile[i];
            if (nSubMissile > 0)
            {
                missileParams.nMissile = nSubMissile;
                D2UnitStrc* pSubMissile = sub_00000001405371A0(pGame, &missileParams);
                if (pSubMissile && pMissilesTxtRecord->n70 > 0)
                {
                    sub_00000001404639A0(pGame, pSubMissile, pTarget, 1);
                }
            }
        }
    }

    return 1;
}
