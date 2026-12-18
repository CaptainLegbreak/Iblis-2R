// 0x0000000140459B90  D2Game\src\Missiles\MissMode.cpp  (D2R)
// Adapted from Iblis-Codex MISSMODE_SrvDo20_BladeCreeper (1.14d): a blade creeper follows a living owner (path placed
// at the owner, current frame 10, then collisions); with no living owner it hits and ends.
struct D2GameStrc;
struct D2UnitStrc;

D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
void sub_00000001404639A0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nParam1, int nParam2);   // 0x00000001404639A0
void sub_0000000140466A40(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget);   // 0x0000000140466A40
void sub_00000001403BD450(D2UnitStrc* pMissile, int nFrames);   // 0x00000001403BD450
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x0000000140459B90
int sub_0000000140459B90(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner || sub_000000014034C2C0(pOwner))
    {
        sub_00000001404639A0(pGame, pMissile, 0, 1);
        return 2;
    }

    sub_0000000140466A40(pGame, pMissile, SUNIT_GetOwner(pGame, pMissile));
    sub_00000001403BD450(pMissile, 10);
    sub_0000000140463100(pGame, pMissile);
    return 1;
}
