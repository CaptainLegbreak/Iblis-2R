#include "D2Assert.h"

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
    void* pSkillsTxt;                       // 0x00
    char _unk0x08[0x4C - 0x08];
    int nOwnerGUID;                         // 0x4C
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    D2SkillStrc* pLeftSkill;                // 0x08
    D2SkillStrc* pRightSkill;               // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char _unk0x0C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char _unk0x18[0x100 - 0x18];
    D2SkillListStrc* pSkills;               // 0x100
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
D2SkillStrc* sub_0000000140248AB0(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x0000000140248AB0
// iblis: differs the unit and its skill, by their layout here
void sub_0000000140249320(D2UnitStrc* pUnit, int nId, int nValue);   // 0x0000000140249320
// iblis: differs the unit, by its layout here
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
bool sub_000000014024AAB0(D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014024AAB0
// iblis: differs the unit and its skill, by their layout here
void D2GAME_AssignSkill(D2UnitStrc* pUnit, int bLeftSkill, int nSkillId, unsigned int nOwnerGUID);   // 0x0000000140368060

inline D2SkillStrc* UNITS_GetRightSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pRightSkill;
}

inline D2SkillStrc* UNITS_GetLeftSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pLeftSkill;
}

inline Target_140313930* UnitGetClient(D2UnitStrc* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
    {
        return nullptr;
    }
    return pPlayer->pPlayerData->pClient;
}

inline void D2GAME_PACKETS_SendPacket(Target_140313930* pTarget, const void* pPacket, unsigned long long nSize)
{
    if (pTarget)
    {
        sub_00000001403147B0(pTarget);
        StringRange_140313930 tRange = { static_cast<const char*>(pPacket), static_cast<const char*>(pPacket) + nSize };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
    }
}

inline void D2GAME_PACKETS_SendPacket0x23(Target_140313930* pTarget, unsigned char nUnitType, int nUnitGUID, unsigned char nHand, short nSkill, int nOwnerGUID)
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

// The copy of D2GAME_AssignSkill for the left hand.
inline void AssignLeftSkill(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    for (int i = 0; i < 1; ++i) {}   // non-original: it keeps the read of the owner before the test
    if (nSkillId == 5)
        return;
    D2SkillStrc* pSkill = sub_0000000140248AB0(pUnit, nSkillId, nOwnerGUID);
    if (pSkill == nullptr)
        return;
    sub_0000000140249320(pUnit, nSkillId, nOwnerGUID);
    nOwnerGUID = -1;
    if (pSkill->nOwnerGUID != -1)
        nOwnerGUID = pSkill->nOwnerGUID;
    if ((!pUnit ? 6 : pUnit->dwUnitType) == 0)
    {
        D2GAME_PACKETS_SendPacket0x23(UnitGetClient(pUnit), static_cast<unsigned char>(!pUnit ? 6 : pUnit->dwUnitType), !pUnit ? -1 : pUnit->dwUnitId, 1, static_cast<short>(nSkillId), nOwnerGUID);
    }
}

struct SkillChoice_1403381C0
{
    int nRightSkillId;                      // 0x00
    int nLeftSkillId;                       // 0x04
    int nRightOwner;                        // 0x08
    int nLeftOwner;                         // 0x0C
};

// Puts the chosen skills on a unit's hands, where they are not there yet and the unit can use them.
// 0x00000001403381C0
void sub_00000001403381C0(D2UnitStrc* pUnit, const SkillChoice_1403381C0* pChoice)
{
    if (pChoice->nLeftSkillId != 0)
    {
        D2SkillStrc* const pSkill = sub_0000000140248AB0(pUnit, pChoice->nLeftSkillId, pChoice->nLeftOwner);
        if (pSkill && pSkill != UNITS_GetLeftSkill(pUnit) && sub_000000014024AAB0(pUnit, pSkill))
            AssignLeftSkill(pUnit, pChoice->nLeftSkillId, pChoice->nLeftOwner);
    }
    if (pChoice->nRightSkillId != 0)
    {
        D2SkillStrc* const pSkill = sub_0000000140248AB0(pUnit, pChoice->nRightSkillId, pChoice->nRightOwner);
        if (pSkill && pSkill != UNITS_GetRightSkill(pUnit) && sub_000000014024AAB0(pUnit, pSkill))
            D2GAME_AssignSkill(pUnit, 0, pChoice->nRightSkillId, pChoice->nRightOwner);
    }
}
