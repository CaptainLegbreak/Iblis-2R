// 0x000000014035ED70  restart a unit's current mode: set its animation speed from the monster record and send a mode change
#include "D2Assert.h"

struct D2GameStrc
{
    char pad[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct Info_14035ED70
{
    char pad00[0x14];
    unsigned int dwFlags;                   // 0x14
};

struct Data_14035ED70
{
    char pad00[0x18];
    Info_14035ED70* pInfo;                  // 0x18
};

struct Owner_14035ED70
{
    char pad000[0x100];
    Data_14035ED70* pData;                  // 0x100
};

struct Anim_14035ED70
{
    char pad00[0x40];
    Owner_14035ED70* pOwner;                // 0x40
    char pad48[4];
    int nState;                             // 0x4C
    char pad50[0x50];
    int nSpeed;                             // 0xA0
    char padA4[4];
    int nBaseSpeed;                         // 0xA8
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int id;                        // 0x08
    int mode;                               // 0x0C
    char pad10[0x28];
    Anim_14035ED70* pAnim;                  // 0x38
};

struct ModeChange
{
    int mode;
    D2UnitStrc* unit;
    D2UnitStrc* target;
    int x, y;
    unsigned char direction, event;
    unsigned short pad22;
    int velocity;
    unsigned char distance, pad29;
    unsigned short pad2A;
};

struct Record_1400670E0
{
    char pad00[0x68];
    short nVelocity;                        // 0x68
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
struct Unit;
void Animation(Unit* pUnit, const char* szName, int nFlags);   // 0x0000000140238EB0
struct SlotState_14038CB80;
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
int sub_000000014038C4A0(D2GameStrc* pGame, ModeChange* pChange, int nFlags);   // 0x000000014038C4A0
// iblis: differs other callers use the result; this one discards it

static inline bool IsFrozen_14035ED70(Owner_14035ED70* pOwner)
{
    if (!pOwner || !pOwner->pData)
        return false;
    Info_14035ED70* pInfo = pOwner->pData->pInfo;
    return pInfo && (pInfo->dwFlags & 0x1000) != 0;
}

static inline void SetAnimSpeed_14035ED70(int nSpeed, D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    Anim_14035ED70* pAnim = pUnit->pAnim;
    if (!pAnim)
        return;
    Owner_14035ED70* pOwner = pAnim->pOwner;
    if (pOwner && pOwner->pData && pOwner->pData->pInfo && (pOwner->pData->pInfo->dwFlags & 0x1000))
        return;

    if (nSpeed != pAnim->nSpeed)
        pAnim->nState = 0xF;
    pAnim->nSpeed = nSpeed;
    pAnim->nBaseSpeed = nSpeed;
}

// 0x000000014035ED70
void sub_000000014035ED70(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY)
{
    int nMode;
    unsigned int nClass;
    if (!pUnit)
    {
        nMode = 0;
        nClass = -1;
    }
    else
    {
        nMode = pUnit->mode;
        nClass = pUnit->dwClassId;
    }

    Record_1400670E0* pRecord = sub_00000001400670E0(pGame->nItemsTxtVersion, (short)nClass);
    SetAnimSpeed_14035ED70(pRecord->nVelocity * 256, pUnit);

    Animation((Unit*)pUnit, "", 0);
    ModeChange tChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tChange);
    tChange.x = nX;
    tChange.y = nY;
    sub_000000014038C4A0(pGame, &tChange, 1);
}
