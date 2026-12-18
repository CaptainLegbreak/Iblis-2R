// 0x00000001404660E0  Source/D2Game/Missiles/MissMode.cpp
// The missile's stored target unit (type and GUID from 0x1403BC610), or null when it has none.
struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001403BC610(D2UnitStrc* pMissile, int* pTargetType, int* pTargetGUID);   // 0x00000001403BC610
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80

// 0x00000001404660E0
D2UnitStrc* sub_00000001404660E0(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    int nTargetGUID = -1;
    int nTargetType = 6;
    sub_00000001403BC610(pMissile, &nTargetType, &nTargetGUID);
    if (nTargetGUID != -1 && nTargetType < 6)
    {
        return SUNIT_GetServerUnit(pGame, nTargetType, nTargetGUID);
    }

    return nullptr;
}
