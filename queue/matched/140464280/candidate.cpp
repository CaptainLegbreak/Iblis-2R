#include "D2Assert.h"
struct D2GameStrc;
struct Info_140464280
{
    char aUnknown00[0x24];
    int nValue;                             // 0x24
};
struct MonsterData_140464280
{
    char aUnknown00[0x38];
    Info_140464280* pInfo;                  // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char aUnknown04[0x0C];
    MonsterData_140464280* pMonsterData;    // 0x10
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
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, ModeChange* pState);   // 0x000000014038CB80
void sub_000000014038C4A0(D2GameStrc* pGame, ModeChange* pChange, int nValue);   // 0x000000014038C4A0
int sub_000000014023A4B0(D2UnitStrc* pUnit);   // 0x000000014023A4B0
int sub_00000001403D4A30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bFlag, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs this caller passes the target unit where others pass 0, a full 64-bit value

struct Call_140464280
{
    char aUnknown00[0x10];
    D2UnitStrc* pTarget;                    // 0x10
    char aUnknown18[0x24 - 0x18];
    int bNear;                              // 0x24
};

inline int Clamp_140464280(int nValue, int nMinimum, int nMaximum)
{
    return nValue < nMinimum ? nMinimum : nValue > nMaximum ? nMaximum : nValue;
}
inline Info_140464280* GetInfo_140464280(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1)
    {
        MonsterData_140464280* pData = pUnit->pMonsterData;
        if (pData)
            return pData->pInfo;
    }
    return nullptr;
}

struct InfoRef_140464280
{
    Info_140464280* pInfo;
};

// Attacks the target when it is near, otherwise walks to it, the faster the less life the unit has left.
// 0x0000000140464280
void sub_0000000140464280(D2GameStrc* pGame, D2UnitStrc* pUnit, Call_140464280* pCall)
{
    D2UnitStrc* pTarget = pCall->pTarget;
    const int bNear = pCall->bNear;
    D2_ASSERT(pUnit);
    if (bNear)
    {
        ModeChange tChange;
        sub_000000014038CB80(pUnit, 4, &tChange);
        tChange.target = pTarget;
        sub_000000014038C4A0(pGame, &tChange, 1);
        return;
    }
    const int nSpeed = (100 - Clamp_140464280(sub_000000014023A4B0(pUnit), 0, 100)) >> 1;
    InfoRef_140464280 tInfo;
    tInfo.pInfo = GetInfo_140464280(pUnit);
    if (nSpeed)
        tInfo.pInfo->nValue = nSpeed;
    sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
}
