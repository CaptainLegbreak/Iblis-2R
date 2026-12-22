#include "D2Assert.h"
struct D2GameStrc;
struct Info_1404AFB60
{
    char aUnknown00[0x24];
    int nValue;                             // 0x24
};
struct MonsterData_1404AFB60
{
    char aUnknown00[0x40];
    Info_1404AFB60* pInfo;                  // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char aUnknown04[0x0C];
    MonsterData_1404AFB60* pMonsterData;    // 0x10
};
struct ModeChange
{
    void* reserved0;
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x, y;
    void* extra1;
    void* extra2;
};
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, ModeChange* pState);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nValue);   // 0x00000001403E4A40
int sub_0000000140281450(D2UnitStrc* pUnit);   // 0x0000000140281450
int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bFlag, unsigned short nFlags);   // 0x000000014042C800
// iblis: differs this caller passes the target unit where others pass 0, a full 64-bit value

struct Call_1404AFB60
{
    char aUnknown00[0x10];
    D2UnitStrc* pTarget;                    // 0x10
    char aUnknown18[0x24 - 0x18];
    int bNear;                              // 0x24
};

inline int Clamp_1404AFB60(int nValue, int nMinimum, int nMaximum)
{
    return nValue < nMinimum ? nMinimum : nValue > nMaximum ? nMaximum : nValue;
}
inline Info_1404AFB60* GetInfo_1404AFB60(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1)
    {
        MonsterData_1404AFB60* pData = pUnit->pMonsterData;
        if (pData)
            return pData->pInfo;
    }
    return nullptr;
}

struct InfoRef_1404AFB60
{
    Info_1404AFB60* pInfo;
};

// Attacks the target when it is near, otherwise walks to it, the faster the less life the unit has left.
// 0x00000001404AFB60
void sub_00000001404AFB60(D2GameStrc* pGame, D2UnitStrc* pUnit, Call_1404AFB60* pCall)
{
    D2UnitStrc* pTarget = pCall->pTarget;
    const int bNear = pCall->bNear;
    D2_ASSERT(pUnit);
    if (bNear)
    {
        ModeChange tChange;
        sub_00000001403E5120(pUnit, 4, &tChange);
        tChange.target = pTarget;
        sub_00000001403E4A40(pGame, &tChange, 1);
        return;
    }
    const int nSpeed = (100 - Clamp_1404AFB60(sub_0000000140281450(pUnit), 0, 100)) >> 1;
    InfoRef_1404AFB60 tInfo;
    tInfo.pInfo = GetInfo_1404AFB60(pUnit);
    if (nSpeed)
        tInfo.pInfo->nValue = nSpeed;
    sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
}
