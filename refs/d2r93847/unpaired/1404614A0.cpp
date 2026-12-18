// 0x00000001404614A0  D2Game\src\Missiles\MissMode.cpp  (D2R)
// Adapted from Iblis-Codex MISSMODE_SrvHit50_PlagueVinesTrail (1.14d): a unit hit early in the trail's life (before
// the missiles.txt hit parameter at +0x70 runs out) ends it.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x70];
    int n70;                                   // +0x70
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
int sub_00000001403BC3E0(D2UnitStrc* pMissile);   // 0x00000001403BC3E0

// 0x00000001404614A0
int sub_00000001404614A0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 5625 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 1;
    }

    if (pUnit)
    {
        const int nFrames = MISSILE_GetFramesElapsed(pMissile);
        if (nFrames < sub_00000001403BC3E0(pMissile) - pMissilesTxtRecord->n70)
        {
            return 2;
        }
    }

    return 0;
}
