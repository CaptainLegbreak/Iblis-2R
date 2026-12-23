#include "D2Assert.h"

// After Iblis-Codex's ITEMMODE_UpdateBookScrollSkillQuantity (1.14d 0x0055C110, Source/D2Game/ITEMS/ItemMode.cpp).

struct Unit;
struct StatList;
struct StatRecord;
struct Client_14035C180;

struct Target_14035EB80
{
    int nId;                                // 0x00
};

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    Target_14035EB80* pClient;              // 0xF0
};

struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char _unk0x10[0x40 - 0x10];
    int nQuantity;                          // 0x40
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

struct StringRange_14035EB80
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pData);
};

extern char g_0000000141A04A30[];   // 0x0000000141A04A30

int sub_0000000140317F20(Unit* pItem);   // 0x0000000140317F20
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int IsA(void* pItem, int nItemType);   // 0x0000000140273980
void sub_00000001402544F0(Unit* unit, int stat, int amount);   // 0x00000001402544F0
void sub_00000001403B3960(unsigned char nFlag, Unit* pUnit, int nSkillId);   // 0x00000001403B3960
void sub_000000014035C180(Client_14035C180* pClient, unsigned char nUnitType, int nUnitId, short n07, unsigned char n09);   // 0x000000014035C180
void* sub_000000014028FAC0(Unit* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014028FAC0
// iblis: differs the owner passed as unsigned: with an int the compiler makes the -1 from a constant it already holds (lea) where the original loads it (mov r8d,-1)
void sub_0000000140290290(Unit* pUnit, int nId, unsigned int nValue);   // 0x0000000140290290
// iblis: differs the value passed as unsigned, as for 0x14028FAC0: an int -1 is made from a constant held in a register with lea, the original loads it
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
void D2GAME_AssignSkill(Unit* pUnit, int bLeftSkill, int nSkillId, unsigned int nOwnerGUID);   // 0x00000001403B3D90

__forceinline Target_14035EB80* UnitGetClient(Unit* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
    {
        return nullptr;
    }
    return pPlayer->pPlayerData->pClient;
}

__forceinline void D2GAME_PACKETS_SendPacket(Target_14035EB80* pTarget, const void* pPacket, unsigned long long nSize)
{
    if (pTarget)
    {
        sub_000000014035FA10(pTarget);
        StringRange_14035EB80 tRange = { static_cast<const char*>(pPacket), static_cast<const char*>(pPacket) + nSize };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
    }
}

__forceinline void D2GAME_PACKETS_SendPacket0x23(Target_14035EB80* pTarget, unsigned char nUnitType, int nUnitGUID, unsigned char nHand, short nSkill, int nOwnerGUID)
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

// D2GAME_AssignSkill (0x1403B3D90) as the link inlined it at the left hand's call, for a left-hand skill.
__forceinline void D2GAME_AssignLeftSkill(Unit* pUnit, int nSkillId, unsigned int nOwnerGUID)
{
    D2SkillStrc* pSkill = (D2SkillStrc*)sub_000000014028FAC0(pUnit, nSkillId, nOwnerGUID);
    if (!pSkill)
    {
        return;
    }

    sub_0000000140290290(pUnit, nSkillId, nOwnerGUID);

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

    StatRecord* pRecord = sub_00000001400F94C0(pUnit->version, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_0000000140250F10(pStatList, nStatId << 16, pRecord);
}

inline D2SkillStrc* SKILLS_GetSkillById(Unit* pUnit, int nSkillId, int nOwnerGUID)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pPath)
    {
        return nullptr;
    }

    for (D2SkillStrc* pSkill = pUnit->pPath->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
        {
            return pSkill;
        }
    }

    return nullptr;
}

// 0x0000000140318140
int ITEMMODE_UpdateBookScrollSkillQuantity(unsigned char nFlag, Unit* pUnit, Unit* hItem, int bAddQuantity)
{
    int nSkillId = sub_0000000140317F20(hItem);
    if (nSkillId != -1)
    {
        int nQuantity = STATLIST_UnitGetStatValue(hItem, 70);
        if (nQuantity || !IsA(hItem, 0x12))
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
                    sub_00000001402544F0(pUnit, 5, nNewQuantity);
                    sub_00000001403B3960(nFlag, pUnit, nSkillId);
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

            sub_000000014035C180((Client_14035C180*)UnitGetClient(pUnit), static_cast<unsigned char>(nUnitType), nUnitGUID, static_cast<short>(nSkillId), static_cast<unsigned char>(nNewQuantity));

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
