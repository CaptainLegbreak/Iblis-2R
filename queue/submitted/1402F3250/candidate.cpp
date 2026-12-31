#include "D2Assert.h"
#include <stdlib.h>

struct D2GameStrc;
struct D2SkillsTxt_1402F3250
{
    short nSkillId;                         // 0x00
    char p02[0x25];
    unsigned char nFlags27;                 // 0x27
};
struct D2SkillStrc_1402F3250
{
    D2SkillsTxt_1402F3250* pSkillsTxt;      // 0x00
    D2SkillStrc_1402F3250* pNextSkill;      // 0x08
    int nMode;                              // 0x10
    char p14[0x38];
    int nOwnerGUID;                         // 0x4C
};
struct D2SkillListStrc_1402F3250
{
    D2SkillStrc_1402F3250* pFirstSkill;     // 0x00
    D2SkillStrc_1402F3250* pLeftSkill;      // 0x08
    D2SkillStrc_1402F3250* pRightSkill;     // 0x10
};
struct Target_140313930
{
    int nId;                                // 0x00
    int nState;                             // 0x04
};
struct D2PlayerDataStrc_1402F3250
{
    char p00[0xF0];
    Target_140313930* pClient;              // 0xF0
};
struct D2StatListExStrc_1402F3250
{
    char p00[0x1C];
    int dwFlags;                            // 0x1C
    char p20[0xAD0];
    unsigned int aStates[8];                // 0xAF0
};
struct D2DynamicPathStrc
{
    char p00[0x2];
    unsigned short wPosX;                   // 0x02
    char p04[0x2];
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char p00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                          // 0x00C
    D2PlayerDataStrc_1402F3250* pPlayerData;  // 0x010
    char p018[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char p040[0x48];
    D2StatListExStrc_1402F3250* pStatListEx;  // 0x088
    char p090[0x20];
    unsigned char nField0xB0;                    // 0x0B0
    char p0B1[0x37];
    int dwOwnerType;                        // 0x0E8
    int dwOwnerGUID;                        // 0x0EC
    char p0F0[0x10];
    D2SkillListStrc_1402F3250* pSkills;     // 0x100
    char p108[0x20];
    int secondaryFlags;                     // 0x128
    char p12C[0x91];
    unsigned char nVersion;                 // 0x1BD
};
struct D2InventoryStrc_1402F3250
{
    int dwSignature;                        // 0x00
    char p04[0x3C];
    D2UnitStrc* pCursorItem;                // 0x40
};
struct D2ActiveRoomStrc;

void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
int SKILLS_GetUseState(D2UnitStrc* pUnit, D2SkillStrc_1402F3250* pSkill);   // 0x000000014024AB50
// iblis: differs the same object under the type this unit uses
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline D2UnitStrc* INVENTORY_GetCursorItem(D2InventoryStrc_1402F3250* pInventory)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}
inline Target_140313930* SUNIT_GetClientFromPlayer(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}
inline D2SkillStrc_1402F3250* SKILLLIST_GetSkill(D2SkillListStrc_1402F3250* pSkills, int nSkillId, int nOwnerGUID)
{
    if (!pSkills)
        return nullptr;
    D2SkillStrc_1402F3250* pSkill = pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    while (pSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
        pSkill = pSkill->pNextSkill;
    }
    return nullptr;
}
inline D2SkillsTxt_1402F3250* SKILLS_GetSkillsTxt(D2SkillStrc_1402F3250* pSkill)
{
    if (!pSkill)
        return nullptr;
    return pSkill->pSkillsTxt;
}
inline int SKILLS_IsRestrictedState(int nState)
{
    switch (nState)
    {
    case 1:
    case 2:
    case 4:
        return 1;
    }
    return 0;
}
// Whether a player's hands are free to use a skill, and the unit is alive.
inline int UNITS_CanUseSkill(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 0)
    {
        if (pUnit->nField0xB0)
            return 0;
        if (INVENTORY_GetCursorItem(static_cast<D2InventoryStrc_1402F3250*>(sub_0000000140236970(pUnit))))
            return 0;
    }
    if (pUnit->mode == 0 || pUnit->mode == 17)
        return 0;
    return 1;
}
// The client is in the game, the unit in a room, and a skill that has to be on one of the hands is there.
inline int PLAYER_IsReady(D2UnitStrc* pUnit, D2SkillStrc_1402F3250* const* ppSkill, const int* pOnHand)
{
    Target_140313930* pClient = SUNIT_GetClientFromPlayer(pUnit);
    if (!pClient || pClient->nState != 4)
        return 0;
    if (!UNITS_GetRoom(pUnit))
        return 0;
    if (*pOnHand && pUnit->pSkills->pLeftSkill != *ppSkill && pUnit->pSkills->pRightSkill != *ppSkill)
        return 0;
    return 1;
}
// The verified callee, kept here so the compiler knows what it does with its parameters, as the link did.
inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosX;
    return 0;
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosY;
    return 0;
}
#define ABS(n) abs(n)

// Whether a place is too far from a unit: more than 50 away on either axis.
// 0x00000001402F21E0
static __declspec(noinline) int sub_00000001402F21E0(D2UnitStrc* pUnit, unsigned short nX, unsigned short nY)
{
    return ABS(UNITS_GetXPosition(pUnit) - nX) > 50 || ABS(UNITS_GetYPosition(pUnit) - nY) > 50;
}

struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nClientId, StringRange_140313930* pRange);
};
extern char g_0000000141915830[];   // 0x0000000141915830
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
#pragma pack(push, 1)
struct D2GSPacketSrv5A
{
    unsigned char nHeader;                  // 0x00
    unsigned char nType;                    // 0x01
    unsigned char nColor;                 // 0x02
    int nParam;                             // 0x03
    char szText[27];                        // 0x07
};
#pragma pack(pop)
__forceinline void D2GAME_PACKETS_SendPacket(Target_140313930* pTarget, const D2GSPacketSrv5A* pInput)
{
    D2GSPacketSrv5A tPacket = *pInput;
    if (pTarget)
    {
        sub_00000001403147B0(pTarget);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
    }
}

inline void SendNotReady(D2UnitStrc* pUnit, int nColor)
{
    D2GSPacketSrv5A tPacket = {};
    tPacket.nHeader = 0x5A;
    tPacket.nType = 14;
    tPacket.nColor = (unsigned char)nColor;
    tPacket.nParam = 0;
    if (pUnit->dwUnitType == 0)
        D2GAME_PACKETS_SendPacket(pUnit->pPlayerData->pClient, &tPacket);
}
// Uses a player's skill at a place: 0 used, 1 not possible now, 2 the skill can't be used.
// 0x00000001402F3250
int sub_00000001402F3250(D2UnitStrc* pUnit, D2SkillStrc_1402F3250** ppSkill, int nX, int nY, int* pMode, int* pOnHand)
{
    if (!pUnit || !*ppSkill)
        return 1;
    if (!UNITS_CanUseSkill(pUnit))
        return 1;
    int nState = SKILLS_GetUseState(pUnit, *ppSkill);
    D2SkillsTxt_1402F3250* pSkillsTxt = SKILLS_GetSkillsTxt(*ppSkill);
    if (!pSkillsTxt)
        return 2;
    int nNew = nState;
    if (SKILLS_IsRestrictedState(nState) && (pSkillsTxt->nFlags27 & 0x10))
    {
        *ppSkill = SKILLLIST_GetSkill(pUnit->pSkills, 0, -1);
        nNew = SKILLS_GetUseState(pUnit, *ppSkill);
        *pOnHand = 0;
    }
    nState = nNew;
    int nMode;
    if (*ppSkill)
        nMode = (*ppSkill)->nMode;
    else
        nMode = 0;
    *pMode = nMode;
    if (nMode == 0)
        return 2;
    if (nState != 0)
    {
        if (nState == 1)
            SendNotReady(pUnit, nState);
        return 2;
    }
    if (!PLAYER_IsReady(pUnit, ppSkill, pOnHand))
        return 1;
    return sub_00000001402F21E0(pUnit, (unsigned short)nX, (unsigned short)nY);
}
