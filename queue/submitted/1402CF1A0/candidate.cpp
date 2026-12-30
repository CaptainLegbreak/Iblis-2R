#include "D2Assert.h"

// After Iblis-Codex's ITEMMODE_UpdateBookScrollSkillQuantity (1.14d 0x0055C110, Source/D2Game/ITEMS/ItemMode.cpp).

struct Unit;
struct StatList;
struct StatRecord;
struct Client_140310F30;

struct Target_140313930
{
    int nId;                                // 0x00
};

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    Target_140313930* pClient;              // 0xF0
};

struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char _unk0x10[0x48 - 0x10];
    int nQuantity;                          // 0x48
    int nOwnerGUID;                         // 0x4C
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
    char _unk0x18[0x88 - 0x18];
    StatList* stats;                        // 0x88
    char _unk0x90[0x100 - 0x90];
    D2SkillListStrc* pPath;                 // 0x100 (the tree's name; it is the skill list here)
    char _unk0x108[0x1BD - 0x108];
    unsigned char version;                  // 0x1BD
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

extern char g_0000000141915830[];   // 0x0000000141915830

int sub_00000001402CEF80(Unit* pItem);   // 0x00000001402CEF80
// iblis: differs the same object under the type this unit uses
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int ITEMSIsA(void* pItem, int nItemType);   // 0x000000014022CD00
// iblis: differs the same object under the type this unit uses
void sub_000000014020E6B0(Unit* unit, int stat, int amount);   // 0x000000014020E6B0
void SKILLS_TryIncreaseSkillLevel(unsigned char nFlag, Unit* pUnit, int nSkillId);   // 0x0000000140367C30
void sub_0000000140310F30(Client_140310F30* pClient, unsigned char nUnitType, int nUnitId, short n07, unsigned char n09);   // 0x0000000140310F30
void* sub_0000000140248AB0(Unit* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x0000000140248AB0
// iblis: differs the owner passed as unsigned: with an int the compiler makes the -1 from a constant it already holds (lea) where the original loads it (mov r8d,-1)
void sub_0000000140249320(Unit* pUnit, int nId, unsigned int nValue);   // 0x0000000140249320
// iblis: differs the value passed as unsigned, as for 0x140248AB0: an int -1 is made from a constant held in a register with lea, the original loads it
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
void D2GAME_AssignSkill(Unit* pUnit, int bLeftSkill, int nSkillId, unsigned int nOwnerGUID);   // 0x0000000140368060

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

    unsigned int nSkillOwner = -1;
    if (pSkill->nOwnerGUID != nSkillOwner)
    {
        nSkillOwner = pSkill->nOwnerGUID;
    }

    if ((!pUnit ? 6 : pUnit->dwUnitType) == 0)
    {
        D2GAME_PACKETS_SendPacket0x23(UnitGetClient(pUnit), static_cast<unsigned char>(!pUnit ? 6 : pUnit->dwUnitType), !pUnit ? -1 : pUnit->id, 1, static_cast<short>(nSkillId), nSkillOwner);
    }
}

inline int STATLIST_UnitGetStatValue(Unit* pUnit, int nStatId)
{
    if (!pUnit)
    {
        return 0;
    }

    StatList* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }

    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->version, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_000000014020BB70(pStatList, nStatId << 16, pRecord);
}

inline D2SkillStrc* SKILLLIST_GetSkill(D2SkillListStrc* pSkills, int nSkillId, int nOwnerGUID)
{
    if (!pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pSkills->pFirstSkill;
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
inline D2SkillStrc* SKILLS_GetSkillById(Unit* pUnit, int nSkillId, int nOwnerGUID)
{
    D2_ASSERT(pUnit);
    return SKILLLIST_GetSkill(pUnit->pPath, nSkillId, nOwnerGUID);
}

// 0x00000001402CF1A0
int ITEMMODE_UpdateBookScrollSkillQuantity(unsigned char nFlag, Unit* pUnit, Unit* hItem, int bAddQuantity)
{
    int nSkillId = sub_00000001402CEF80(hItem);
    if (nSkillId != -1)
    {
        int nQuantity = STATLIST_UnitGetStatValue(hItem, 70);
        if (nQuantity || !ITEMSIsA(hItem, 0x12))
        {
            if (!nQuantity)
            {
                nQuantity = 1;
            }

            D2SkillStrc* hSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
            int nNewQuantity;
            if (bAddQuantity)
            {
                if (!hSkill)
                {
                    nNewQuantity = nQuantity;
                    sub_000000014020E6B0(pUnit, 5, nNewQuantity);
                    SKILLS_TryIncreaseSkillLevel(nFlag, pUnit, nSkillId);
                    hSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
                    D2_ASSERT(hSkill);
                }
                else
                {
                    nNewQuantity = hSkill->nQuantity + nQuantity;
                }
            }
            else
            {
                if (hSkill)
                {
                    nNewQuantity = hSkill->nQuantity - nQuantity;
                    if (nNewQuantity < 0)
                    {
                        nNewQuantity = 0;
                    }
                }
                else
                {
                    D2_ASSERT(false);
                }
            }

            hSkill->nQuantity = nNewQuantity;

            int nUnitGUID;
            int nUnitType;
            if (!pUnit)
            {
                nUnitGUID = -1;
                nUnitType = 6;
            }
            else
            {
                nUnitGUID = pUnit->id;
                nUnitType = pUnit->dwUnitType;
            }

            sub_0000000140310F30((Client_140310F30*)UnitGetClient(pUnit), static_cast<unsigned char>(nUnitType), nUnitGUID, static_cast<short>(nSkillId), static_cast<unsigned char>(nNewQuantity));

            if (!nNewQuantity)
            {
                if (pUnit->pPath->pLeftSkill == hSkill)
                {
                    D2GAME_AssignLeftSkill(pUnit, 0, -1);
                }

                if (pUnit->pPath->pRightSkill == hSkill)
                {
                    D2GAME_AssignSkill(pUnit, 0, 0, -1);
                }
            }

            return 1;
        }
    }

    return 0;
}
