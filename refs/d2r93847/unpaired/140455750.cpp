// 0x0000000140455750  Source/D2Game/Missiles/MissMode.cpp
// Server missile do function 4 (missiles.txt pSrvDoFunc), used by D2R's binddemonchannel: the channel follows its
// target unit (stopping its path) while the target is alive and out of town; when the target is gone or (with
// the record's +0x5C set) dead, the missile hits (0x1404639A0) and ends.

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x5C];
    int n5C;                                         // +0x5C
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
void sub_00000001403BC610(D2UnitStrc* pMissile, int* pTargetType, int* pTargetGUID);   // 0x00000001403BC610
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
void sub_0000000140466A40(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget);   // 0x0000000140466A40
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void PATH_SetVelocity(D2DynamicPathStrc* pPath, int nVelocity, const char* szFile, int nLine);   // 0x0000000140342AE0
// iblis: differs D2R passes the caller's file and line (r8, r9) as PATH_SetVelocity's third and fourth arguments
int sub_0000000140466B40(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140466B40
void sub_00000001404639A0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nParam1, int nParam2);   // 0x00000001404639A0

// 0x0000000140455750
int sub_0000000140455750(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 6958 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 2;
    }

    const int bEndOnDeath = pMissilesTxtRecord->n5C;
    D2UnitStrc* pTarget = nullptr;
    {
        // the target's type and GUID; the scope ends before the tail call (their addresses are taken)
        int nTargetGUID = -1;
        int nTargetType = 6;
        sub_00000001403BC610(pMissile, &nTargetType, &nTargetGUID);
        if (nTargetGUID != -1 && nTargetType < 6)
        {
            pTarget = SUNIT_GetServerUnit(pGame, nTargetType, nTargetGUID);
        }
    }

    if (pTarget)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
        if (!pRoom || sub_00000001402F0750(pRoom))
        {
            return 2;
        }

        if (bEndOnDeath > 0 && sub_000000014034C2C0(pTarget))
        {
            sub_00000001404639A0(pGame, pMissile, 0, 1);
            return 2;
        }

        sub_0000000140466A40(pGame, pMissile, pTarget);
        D2DynamicPathStrc* pPath = sub_000000014034AE80(pMissile);
        if (pPath)
        {
#line 6994 "D2Game\\src\\Missiles\\MissMode.cpp"
            PATH_SetVelocity(pPath, 0, __FILE__, __LINE__);
        }
    }
    else if (bEndOnDeath > 0)
    {
        sub_00000001404639A0(pGame, pMissile, 0, 1);
        return 2;
    }

    return sub_0000000140466B40(pGame, pMissile);
}
