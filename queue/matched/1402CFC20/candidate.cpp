#include "D2Assert.h"

// After Iblis-Codex's ITEMMODE_RefreshSkillsForEquippedWeapons (1.14d 0x0055C5C0, Source/D2Game/ITEMS/ItemMode.cpp).

struct Unit;

struct Target_140313930
{
    int nId;                                // 0x00
};

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    Target_140313930* pClient;              // 0xF0
};

struct D2SkillStrc
{
    char _unk0x00[0x4C];
    int nOwnerGUID;                         // 0x44
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    D2SkillStrc* pLeftSkill;                // 0x08
    D2SkillStrc* pRightSkill;               // 0x10
};

struct Unit
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int id;                  // 0x08
    char _unk0x0C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char _unk0x18[0x100 - 0x18];
    D2SkillListStrc* pPath;                 // 0x100 (the tree's name; it is the skill list here)
};

struct Inventory
{
    unsigned int signature;               // 0x00
};

struct BodyLocs_1402CFC20
{
    char _unk0x00[0x20];
    Unit* pRightHand;                 // 0x20
    Unit* pLeftHand;                  // 0x28
};

struct Grid
{
    char _unk0x00[0x18];
    BodyLocs_1402CFC20* slots;          // 0x18
};

#pragma pack(push, 1)
struct D2GSPacketSrv23
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitGUID;                          // 0x02
    unsigned char nHand;                    // 0x06
    short nSkill;                           // 0x07
    int nOwnerGUID;                         // 0x09
};
#pragma pack(pop)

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
    virtual void Send(int nTarget, StringRange_140313930* pData);
};

struct GridInfo;
struct Info;
struct Game_14024AAB0;
struct Entry_14024AAB0;
extern GridInfo g_GridInfo;   // 0x00000001418A6950
extern char g_0000000141915830[];   // 0x0000000141915830

void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
Unit* sub_000000014023FBB0(Inventory* pInventory);   // 0x000000014023FBB0
Grid* INVENTORY_GetGrid(Inventory* pInventory, unsigned long long nIndex, const Info* pInfo);   // 0x000000014023E110
int IsA(void* pItem, int nItemType);   // 0x000000014022CD00
int ITEMMODE_IsThrowSkillUsable(Unit* pUnit, D2SkillStrc* pSkill);   // 0x00000001402CFB50
void sub_000000014023D0A0(Unit* pUnit);   // 0x000000014023D0A0
void sub_000000014023D010(Unit* pUnit);   // 0x000000014023D010
void* sub_0000000140248AB0(Unit* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x0000000140248AB0
// iblis: differs the owner passed as unsigned: with an int the compiler makes the -1 from the 2 it holds in r15 (lea r8d,[r15-3]) where the original loads it (mov r8d,-1)
void sub_0000000140249320(Unit* pUnit, int nId, unsigned int nValue);   // 0x0000000140249320
// iblis: differs the value passed as unsigned, as for 0x140248AB0: an int -1 is made from the 2 in r15 with lea, the original loads it
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
bool sub_000000014024AAB0(Game_14024AAB0* pUnit, Entry_14024AAB0* pSkill);   // 0x000000014024AAB0
void ITEMMODE_RestoreSkill(Unit* pUnit, int bLeft, D2SkillStrc* pSkill);   // 0x00000001402CFA40
void D2GAME_AssignSkill(Unit* pUnit, int bLeftSkill, int nSkillId, unsigned int nOwnerGUID);   // 0x0000000140368060

inline Unit* INVENTORY_GetBodyLocItem(Inventory* pInventory, int bLeft)
{
    if (pInventory->signature != 0x1020304)
    {
        return nullptr;
    }

    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
    if (!pGrid)
    {
        return nullptr;
    }

    return bLeft ? pGrid->slots->pLeftHand : pGrid->slots->pRightHand;
}

__forceinline Target_140313930* UnitGetClient(Unit* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
    {
        return nullptr;
    }
    return pPlayer->pPlayerData->pClient;
}

__forceinline void D2GAME_PACKETS_SendPacket(Target_140313930* pTarget, const void* pPacket, unsigned long long nSize)
{
    if (pTarget)
    {
        sub_00000001403147B0(pTarget);
        StringRange_140313930 tRange = { static_cast<const char*>(pPacket), static_cast<const char*>(pPacket) + nSize };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
    }
}

__forceinline void D2GAME_PACKETS_SendPacket0x23(Target_140313930* pTarget, unsigned char nUnitType, int nUnitGUID, unsigned char nHand, short nSkill, int nOwnerGUID)
{
    D2GSPacketSrv23 tPacket;
    tPacket.nHeader = 0x23;
    tPacket.nUnitType = nUnitType;
    tPacket.nHand = nHand;
    tPacket.nUnitGUID = nUnitGUID;
    tPacket.nSkill = nSkill;
    tPacket.nOwnerGUID = nOwnerGUID;
    D2GAME_PACKETS_SendPacket(pTarget, &tPacket, sizeof(tPacket));
}

// D2GAME_AssignSkill (0x140368060) as the link inlined it at the left hand's call, for a left-hand skill.
__forceinline void D2GAME_AssignLeftSkill(Unit* pUnit, int nSkillId, unsigned int nOwnerGUID)
{
    D2SkillStrc* pSkill = (D2SkillStrc*)sub_0000000140248AB0(pUnit, nSkillId, nOwnerGUID);
    if (!pSkill)
    {
        return;
    }

    sub_0000000140249320(pUnit, nSkillId, nOwnerGUID);

    int nSkillOwner = -1;
    if (pSkill->nOwnerGUID != nSkillOwner)
    {
        nSkillOwner = pSkill->nOwnerGUID;
    }

    if ((!pUnit ? 6 : pUnit->dwUnitType) == 0)
    {
        D2GAME_PACKETS_SendPacket0x23(UnitGetClient(pUnit), static_cast<unsigned char>(!pUnit ? 6 : pUnit->dwUnitType), !pUnit ? -1 : pUnit->id, 1, static_cast<short>(nSkillId), nSkillOwner);
    }
}

// 0x00000001402CFC20
void ITEMMODE_RefreshSkillsForEquippedWeapons(Unit* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
    {
        return;
    }

    Inventory* pInventory = (Inventory*)sub_0000000140236970(pUnit);
    if (!pInventory)
    {
        return;
    }

    Unit* pMainWeapon = sub_000000014023FBB0(pInventory);
    Unit* pOtherWeapon = INVENTORY_GetBodyLocItem(pInventory, 0);
    Unit* pLeftHand = INVENTORY_GetBodyLocItem(pInventory, 1);
    if (pMainWeapon == pOtherWeapon)
    {
        pOtherWeapon = pLeftHand;
    }

    if (pOtherWeapon && !IsA(pOtherWeapon, 0x2D))
    {
        pOtherWeapon = nullptr;
    }

    if (!pMainWeapon)
    {
        return;
    }

    int bThrown = IsA(pMainWeapon, 0x30) && !IsA(pMainWeapon, 0x2E);
    D2SkillStrc* pLeftSkill = pUnit->pPath->pLeftSkill;
    if (bThrown && !ITEMMODE_IsThrowSkillUsable(pUnit, pLeftSkill))
    {
        sub_000000014023D0A0(pUnit);
        D2GAME_AssignLeftSkill(pUnit, 2, -1);
        pLeftSkill = pUnit->pPath->pLeftSkill;
    }

    if (!sub_000000014024AAB0((Game_14024AAB0*)pUnit, (Entry_14024AAB0*)pLeftSkill))
    {
        ITEMMODE_RestoreSkill(pUnit, 1, pLeftSkill);
    }

    bThrown = pOtherWeapon && IsA(pOtherWeapon, 0x30) && !IsA(pOtherWeapon, 0x2E);
    D2SkillStrc* pRightSkill = pUnit->pPath->pRightSkill;
    if (bThrown && !ITEMMODE_IsThrowSkillUsable(pUnit, pRightSkill))
    {
        sub_000000014023D010(pUnit);
        D2GAME_AssignSkill(pUnit, 0, 4, -1);
        pRightSkill = pUnit->pPath->pRightSkill;
    }

    if (!sub_000000014024AAB0((Game_14024AAB0*)pUnit, (Entry_14024AAB0*)pRightSkill))
    {
        ITEMMODE_RestoreSkill(pUnit, 0, pRightSkill);
    }
}
