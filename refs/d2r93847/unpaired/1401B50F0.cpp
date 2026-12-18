// 0x00000001401B50F0  Source/D2Client/Unit/Missile.cpp
// D2R-only client missile do function 74 (missiles.txt pCltDoFunc), used by binddemonchannel and
// miasmachainscloud: the missile follows its target unit, then moves as client do 1 does.

struct D2UnitStrc;

void sub_00000001403BC610(D2UnitStrc* pMissile, int* pTargetType, int* pTargetGUID);   // 0x00000001403BC610
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
void sub_0000000140381820_CopyPathPosition(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140381820
void sub_00000001403BD340(D2UnitStrc* pMissile);   // 0x00000001403BD340
void sub_00000001401B5380(D2UnitStrc* pMissile, float fFrames);   // 0x00000001401B5380

// 0x00000001401B50F0
void sub_00000001401B50F0(D2UnitStrc* pMissile, float fFrames)
{
    // follow the target; the scope ends before the tail call (the locals' addresses are taken)
    {
        int nTargetType = 6;
        int nTargetGUID = -1;
        sub_00000001403BC610(pMissile, &nTargetType, &nTargetGUID);
        if (nTargetType != 6 && nTargetGUID != -1)
        {
            D2UnitStrc* pTarget = sub_000000014009A5D0_FindUnit(nTargetGUID, nTargetType);
            if (pTarget)
            {
                sub_0000000140381820_CopyPathPosition(pMissile, pTarget);
            }
        }
    }

    sub_00000001403BD340(pMissile);
    sub_00000001401B5380(pMissile, fFrames);
}
