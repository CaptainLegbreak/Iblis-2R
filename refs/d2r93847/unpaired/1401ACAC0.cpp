// 0x00000001401ACAC0  D2Client\src\Unit\Missile.cpp
// MISSILE_CltHitUnit. Adapted from Iblis-Codex's MISSILE_CltHitUnit (1.14d 0x004CF3C0, Source/D2Client/UNIT/Missile.cpp):
// D2R passes the missile's skill to both owner checks, decides the blocked/ending result from cltHitPar[2] and gives
// the sub missile the missile's cast id.

struct D2UnitStrc;

struct D2MissilesTxt
{
    char _unk0x00[0x4E];
    short wCltHitSubMissile[1];                      // +0x4E
    char _unk0x50[0x08];
    short wProgOverlay;                              // +0x58
    char _unk0x5A[0x36];
    int dwCltHitPar[3];                              // +0x90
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
    int nCastId;                                    // +0x68
    unsigned char pad006C[0x2C];
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nId);   // 0x0000000140166040
// iblis: differs the call zero-extends the data set again (movzx ecx, bl), so this caller sees an unsigned char parameter
D2UnitStrc* CUNIT_GetOwnerUnit(D2UnitStrc* pUnit);   // 0x000000014009A7B0
int sub_00000001403BC450(D2UnitStrc* pMissile); // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile); // 0x00000001403BB470
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
int sub_0000000140097040(D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nSkill);   // 0x0000000140097040
int sub_0000000140096E80(D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nSkill);   // 0x0000000140096E80
void sub_0000000140150280(D2UnitStrc* pUnit, int nOverlay, int nParam1, int nParam2, int nParam3, int nParam4, int nParam5); // 0x0000000140150280
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int MONSTERS_IsDemon(D2UnitStrc* pMonster); // 0x00000001403AF190
int MONSTERS_IsUndead(D2UnitStrc* pUnit); // 0x00000001403AF2C0
D2UnitStrc* sub_00000001401B7760_CreateMissile(D2MissileStrc* pParams, int nUnused);   // 0x00000001401B7760

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// 0x00000001401ACAC0
int MISSILE_CltHitUnit(D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pMissile);
#line 3410 "D2Client\\src\\Unit\\Missile.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 1;
    }

    if (!pUnit)
    {
        return 1;
    }

    D2UnitStrc* pOwner = CUNIT_GetOwnerUnit(pMissile);
    if (pMissilesTxtRecord->dwCltHitPar[0] && pOwner)
    {
        const int nSkill = sub_00000001403BC450(pMissile);
        if (sub_0000000140097040(pOwner, pUnit, nSkill) || sub_0000000140096E80(pOwner, pUnit, nSkill))
        {
            if (pMissilesTxtRecord->wProgOverlay > 0)
            {
                sub_0000000140150280(pUnit, pMissilesTxtRecord->wProgOverlay, 2, 0, 0, 0, 0);
            }

            if (pMissilesTxtRecord->dwCltHitPar[2] != 1 && pMissilesTxtRecord->dwCltHitPar[2] != 3)
            {
                return 0;
            }

            return 1;
        }
    }

    bool bCanHit = false;
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
        bCanHit = pMissilesTxtRecord->dwCltHitPar[1] == 0;
        break;

    case 1:
        switch (pMissilesTxtRecord->dwCltHitPar[1])
        {
        case 0:
            bCanHit = true;
            break;

        case 1:
            bCanHit = MONSTERS_IsUndead(pUnit) != 0;
            break;

        case 2:
            bCanHit = MONSTERS_IsDemon(pUnit) != 0;
            break;

        case 3:
            bCanHit = MONSTERS_IsDemon(pUnit) || MONSTERS_IsUndead(pUnit);
            break;
        }
        break;
    }

    if (!bCanHit)
    {
        return 0;
    }

    if (pMissilesTxtRecord->wCltHitSubMissile[0] >= 0)
    {
        D2MissileStrc tMissile;
        memset(&tMissile, 0, sizeof(tMissile));
        tMissile.pOwner = pOwner;
        tMissile.pOrigin = pMissile;
        tMissile.nSkill = sub_00000001403BC450(pMissile);
        tMissile.nSkillLevel = sub_00000001403BB470(pMissile);
        tMissile.nCastId = GetUnitCastId(pMissile);
        tMissile.nMissile = 0xCC;
        sub_00000001401B7760_CreateMissile(&tMissile, 0);
    }

    if (pMissilesTxtRecord->dwCltHitPar[2] != 2 && pMissilesTxtRecord->dwCltHitPar[2] != 3)
    {
        return 0;
    }

    return 1;
}
