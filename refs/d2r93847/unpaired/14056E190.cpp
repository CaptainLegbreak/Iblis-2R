// 0x000000014056E190  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo040_RoyalStrike_ProgressiveFn1 (1.14d): fire the progressive skill's missile
// (0x140571700) at the target position; D2R passes the caster's cast id to the missile.
struct D2GameStrc;
struct D2UnitStrc;

int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140571700
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000140433700(D2GameStrc* pGame, D2UnitStrc* pOwner, int nSkillId, int nSkillLevel, int nCastId, int nMissile, int nX, int nY);   // 0x0000000140433700

// 0x000000014056E190
int sub_000000014056E190(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    int nX;
    int nY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY) || nSkillLevel <= 0)
    {
        return 0;
    }

    const int nMissileId = sub_0000000140571700(pUnit, nSkillId);
    if (nMissileId <= 0)
    {
        return 0;
    }

    const int nTargetY = nY;
    const int nTargetX = nX;
    sub_0000000140433700(pGame, pUnit, nSkillId, nSkillLevel, GetUnitCastId(pUnit), nMissileId, nTargetX, nTargetY);
    return 1;
}
