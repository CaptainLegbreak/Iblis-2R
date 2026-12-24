struct D2GameStrc;
struct D2UnitStrc;
struct D2SkillsTxt
{
    char pad00[0x29];
    unsigned char nFlags29;                 // +0x29
    char pad2A[0x15C];
    unsigned short wResultFlags;            // +0x186
};
struct D2DamageStrc
{
    unsigned int dwHitFlags;                // +0x00
    unsigned short wResultFlags;            // +0x04
};
int sub_000000014024BD10(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024BD10
unsigned short SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x00000001403507F0

// 93847: 0x0000000140437000 (no function here; every other marker is this build's)
void SKILLS_RollResultFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel, D2DamageStrc* pDamage, int nRangeOffset)
{
    if (!(pSkillsTxtRecord->wResultFlags & 1))
    {
        pDamage->wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, sub_000000014024BD10(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & 1) != 0, nRangeOffset);
        if (pDamage->wResultFlags & 1)
        {
            pDamage->wResultFlags |= pSkillsTxtRecord->wResultFlags;
        }
    }
    else
    {
        pDamage->wResultFlags = pSkillsTxtRecord->wResultFlags;
    }
}
