// 0x00000001403AAB10  restart a unit's current mode: set its animation speed from the monster record and send a mode change
#include "D2Assert.h"

struct D2GameStrc
{
    char pad[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct Info_1403AAB10
{
    char pad00[0x14];
    unsigned int dwFlags;                   // 0x14
};

struct Data_1403AAB10
{
    char pad00[0x18];
    Info_1403AAB10* pInfo;                  // 0x18
};

struct Owner_1403AAB10
{
    char pad000[0x100];
    Data_1403AAB10* pData;                  // 0x100
};

struct Anim_1403AAB10
{
    char pad00[0x40];
    Owner_1403AAB10* pOwner;                // 0x40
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
    Anim_1403AAB10* pAnim;                  // 0x38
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

struct Record_14006CAE0
{
    char pad00[0x68];
    short nVelocity;                        // 0x68
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
struct Unit;
void Animation(Unit* pUnit, const char* szName, int nFlags);   // 0x000000014027FE50
struct SlotState_1403E5120;
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
int sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nFlags);   // 0x00000001403E4A40
// iblis: differs other callers use the result; this one discards it
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

static inline bool IsFrozen_1403AAB10(Owner_1403AAB10* pOwner)
{
    if (!pOwner || !pOwner->pData)
        return false;
    Info_1403AAB10* pInfo = pOwner->pData->pInfo;
    return pInfo && (pInfo->dwFlags & 0x1000) != 0;
}

static inline void SetAnimSpeed_1403AAB10(int nSpeed, D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    Anim_1403AAB10* pAnim = pUnit->pAnim;
    if (!pAnim)
        return;
    Owner_1403AAB10* pOwner = pAnim->pOwner;
    if (pOwner && pOwner->pData && pOwner->pData->pInfo && (pOwner->pData->pInfo->dwFlags & 0x1000))
        return;

    if (nSpeed != pAnim->nSpeed)
        pAnim->nState = 0xF;
    pAnim->nSpeed = nSpeed;
    pAnim->nBaseSpeed = nSpeed;
}

// 0x00000001403AAB10
void sub_00000001403AAB10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY)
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

    Record_14006CAE0* pRecord = sub_000000014006CAE0(pGame->nItemsTxtVersion, (short)nClass);
    SetAnimSpeed_1403AAB10(pRecord->nVelocity * 256, pUnit);

    Animation((Unit*)pUnit, g_00000001415F6C40, 0);
    ModeChange tChange;
    sub_00000001403E5120(pUnit, nMode, (SlotState_1403E5120*)&tChange);
    tChange.x = nX;
    tChange.y = nY;
    sub_00000001403E4A40(pGame, &tChange, 1);
}
