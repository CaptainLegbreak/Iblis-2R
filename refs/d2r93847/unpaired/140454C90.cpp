// 0x0000000140454C90  D2Game\src\Missiles\MissMode.cpp  (D2R)
// Adapted from Iblis-Codex MISSMODE_SrvDo36_BaalFxControl (1.14d): near the end of its life (100 frames left), the
// Baal effect opens its portal once (0x1404673B0, the same opener as hit 57), then handles collisions.
struct D2GameStrc;
struct D2UnitStrc;

int MISSILE_GetFramesLeft(const D2UnitStrc* pMissile);   // 0x00000001403BB1E0
unsigned char sub_00000001403BC110(D2UnitStrc* pMissile);   // 0x00000001403BC110
void MISSMODE_BaalFxOpenPortal(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x00000001404673B0
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x0000000140454C90
int sub_0000000140454C90(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    const int nFramesLeft = MISSILE_GetFramesLeft(pMissile);
    if (!sub_00000001403BC110(pMissile) && nFramesLeft <= 100)
    {
        MISSMODE_BaalFxOpenPortal(pGame, pMissile);
    }

    return sub_0000000140463100(pGame, pMissile);
}
