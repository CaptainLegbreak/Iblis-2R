// From Iblis-Codex PLRMODE_EndAnimation (1.14d 0x00581020, Source/D2Game/PLAYER/PlrModes.cpp), as D2R has it:
// death goes through the start-dead steps inlined, and mode 19 (knockback) restores its path slot first.
#include "D2Assert.h"

extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct D2ActiveRoomStrc;
struct Record_1401B7560
{
    char unk0x00[0x26];
    unsigned char nFlags26;                 // 0x26
};

struct D2SkillsTxtStub
{
    short nSkillId;                         // 0x00
    char unk0x02[0x22];
    unsigned char nFlags24;                 // 0x24
};

struct D2SkillStrc
{
    D2SkillsTxtStub* pSkillsTxt;            // 0x00
};

struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};

struct Settings_077F30
{
    char pad0[0xC];
    int n0C;
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct Slot_0000000140225D10
{
    char pad0[0xC];
    int nValue;   // 0x0C
    char pad10[0x1C];
};

struct Slots_0000000140225D10
{
    Slot_0000000140225D10 aSlots[8];
    int nCurrent;    // 0x160
    char bActive;    // 0x164
};

struct D2DynamicPathStrc
{
    unsigned short wPosXFraction;           // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wPosYFraction;           // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x8];
    int dwPosX;                             // 0x10
    int dwPosY;                             // 0x14
    char unk0x18[0x28];
    int* pState;                            // 0x40
    unsigned int nFlags;                    // 0x48
    char pad4C[0x33C];
    Slots_0000000140225D10* pSlots;         // 0x388
};

struct D2ClientStrc
{
    char unk0x00[0xE];
    unsigned short wFlags;                  // 0x0E
};

struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    int mode;                               // 0x0C
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char unk0x18[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0xC0];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x20];
    unsigned int dwFlagEx;                  // 0x128
};

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int n170;                               // 0x170
    char unk0x174[0x568C];
    unsigned long long qwTick5800;          // 0x5800
};

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_00000001402C9DD0(D2GameStrc* pGame);   // 0x00000001402C9DD0
void PLAYERPETS_RemoveAll(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403179E0
void sub_000000014032C900(D2UnitStrc* pUnit);   // 0x000000014032C900
void sub_000000014032D230(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x000000014032D230
void sub_000000014032D9E0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D9E0
int sub_0000000140334450(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg3, int nArg4, int nArg5);   // 0x0000000140334450
void sub_0000000140334610(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY);   // 0x0000000140334610
void sub_00000001403352C0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403352C0
void sub_00000001403353C0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, D2ActiveRoomStrc* pRoom);   // 0x00000001403353C0
void sub_0000000140337960(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY);   // 0x0000000140337960
void sub_00000001403383A0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403383A0
void sub_00000001403384C0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403384C0

// The helpers below have no call here: the link inlined them (bodies after Iblis-Codex).
inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit)
{
    if (pUnit->pSkills)
        return pUnit->pSkills->pUsedSkill;
    return nullptr;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->dwPosX;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosX : 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->dwPosY;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosY : 0;
    }
}

inline void PATH_SetFlag20(D2DynamicPathStrc* pPath, int bSet)
{
    unsigned int nFlags = pPath->nFlags;
    if (bSet)
        nFlags |= 0x20;
    else
        nFlags &= ~0x20u;
    pPath->nFlags = nFlags;
    if (!bSet && pPath->pState && *pPath->pState == 0 && (nFlags & 0x10))
    {
        Slots_0000000140225D10* pSlots = pPath->pSlots;
        if (pSlots && pSlots->bActive)
        {
            if (pSlots->aSlots[pSlots->nCurrent].nValue == 0)
                pSlots->aSlots[pSlots->nCurrent].nValue = g_0000000141D22448->n0C;
        }
    }
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void PLRMODE_HandleDepletedWeapons(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_00000001403383A0(pGame, pUnit);
    sub_00000001403384C0(pGame, pUnit);
}

// 0x0000000140338F70
void PLRMODE_EndAnimation(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventCustomId, int nEventCustomParam, int nUnused)
{
    D2_ASSERT(pUnit);

    const int nAnimMode = pUnit->mode;
    switch (nAnimMode)
    {
    case 7:
    case 8:
    case 11:
        PLRMODE_HandleDepletedWeapons(pGame, pUnit);
        break;

    default:
    {
        D2SkillStrc* pUsedSkill = UNITS_GetUsedSkill(pUnit);
        if (!pUsedSkill)
            break;

        Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(pGame->nItemsTxtVersion, pUsedSkill->pSkillsTxt->nSkillId);
        if (!pSkillsTxtRecord || !(pSkillsTxtRecord->nFlags26 & 4))
            break;

        PLRMODE_HandleDepletedWeapons(pGame, pUnit);
        break;
    }
    }

    switch (nAnimMode)
    {
    case 0:
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        sub_00000001403353C0(pGame, pUnit, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit), pRoom);
        pUnit->dwFlagEx &= ~0x1000000u;
        PLAYERPETS_RemoveAll(pGame, pUnit);
        D2ClientStrc* pClient = pUnit->dwUnitType == 0 ? pUnit->pPlayerData->pClient : nullptr;
        pClient->wFlags |= 8;
        if (pClient->wFlags & 4)
        {
            sub_00000001402C9DD0(pGame);
            pGame->qwTick5800 = GetTickCount64();
        }
        sub_000000014032D230(pGame, pUnit, 17);
        sub_000000014032C900(pUnit);
        sub_00000001403352C0(pGame, pUnit);
        sub_000000014032D9E0(pGame, pUnit);
        return;
    }

    case 19:
        break;

    default:
        sub_0000000140334610(pGame, pUnit, 1, 0, 0);
        return;
    }

    PATH_SetFlag20(UNITS_GetDynamicPath(pUnit), 0);

    D2_ASSERT(pGame);
    if (sub_0000000140334450(pGame, pUnit, 4, 0, 0))
        return;

    switch (pUnit->mode)
    {
    case 4:
    case 9:
    case 19:
        STATLIST_SetUnitStat(pUnit, 183, pGame->n170, 0);
        break;

    case 13:
    {
        D2SkillStrc* pUsedSkill = UNITS_GetUsedSkill(pUnit);
        if (pUsedSkill && pUsedSkill->pSkillsTxt && (pUsedSkill->pSkillsTxt->nFlags24 & 0x10))
            STATLIST_SetUnitStat(pUnit, 183, pGame->n170, 0);
        break;
    }
    }

    sub_0000000140337960(pGame, pUnit, 5, -1, 0);
}
