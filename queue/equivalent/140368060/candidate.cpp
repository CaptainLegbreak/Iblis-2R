#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;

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
    char _unk0x08[0x44 - 0x08];
    int nOwnerGUID;                         // 0x44
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    D2SkillStrc* pLeftSkill;                // 0x08
    D2SkillStrc* pRightSkill;               // 0x10
};

struct D2EventTimerStrc
{
    unsigned char nEventType;               // 0x00
    char _unk0x01[0x18 - 0x01];
    int nCustomId;                          // 0x18
    char _unk0x1C[0x38 - 0x1C];
    D2EventTimerStrc* pNext;                // 0x38
};

struct D2StatListStrc
{
    char _unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char _unk0x20[0xB30 - 0x20];
    unsigned int dwStates[8];               // 0xB30
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char _unk0x0C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char _unk0x18[0x88 - 0x18];
    D2StatListStrc* pStatListEx;            // 0x88
    char _unk0x90[0xD8 - 0x90];
    D2GameStrc* pGame;                      // 0xD8
    char _unk0xE0[0x100 - 0xE0];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x148 - 0x108];
    D2EventTimerStrc* pEventTimers;         // 0x148
    char _unk0x150[0x1BD - 0x150];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1401B7560
{
    char _unk0x00[0x24];
    unsigned char nFlags[4];                // 0x24
    char _unk0x28[0xA0 - 0x28];
    short nAuraState;                       // 0xA0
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

struct D2DataTablesStrc
{
    char _unk0x00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern char g_0000000141915830[];   // 0x0000000141915830
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
D2SkillStrc* sub_0000000140248AB0(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x0000000140248AB0
void sub_0000000140249320(D2UnitStrc* pUnit, int nId, int nValue);   // 0x0000000140249320
void sub_00000001402493E0(D2UnitStrc* pUnit, int nId, int nValue);   // 0x00000001402493E0
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
D2StatListStrc* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void STATLIST_FreeStatList(unsigned char nVersion, D2StatListStrc* pStatList);   // 0x000000014020D610
void sub_00000001402EB5B0(D2GameStrc* pGame, D2EventTimerStrc* pTimer);   // 0x00000001402EB5B0
void sub_00000001403678D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId);   // 0x00000001403678D0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    return pUnit->nDataSet;
}

inline int DATATBLS_GetStatesTxtRecordCount(unsigned char nDataSet)
{
    return DATATBLS_GetDataTables(nDataSet)->nStatesTxtRecordCount;
}

inline bool STATES_IsValid(unsigned char nDataSet, const short& nState)
{
    return nState >= 0 || nState < DATATBLS_GetStatesTxtRecordCount(nDataSet);
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
    {
        return 0;
    }

    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        if (nState < DATATBLS_GetDataTables(pUnit->nDataSet)->nStatesTxtRecordCount)
        {
            D2StatListStrc* pStatList = pUnit->pStatListEx;
            if (pStatList && pStatList->dwFlags < 0)
            {
                return (pStatList->dwStates[nState >> 5] & (1 << (nState & 31))) != 0;
            }
        }
        break;
    }
    return 0;
}

inline D2SkillStrc* UNITS_GetRightSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pRightSkill;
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

inline void STATLIST_ExpireUnitStatList(D2UnitStrc* pUnit, D2StatListStrc* pStatList)
{
    sub_000000014020D2B0(UNITS_GetDataSet(pUnit), pStatList);
}

inline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nCustomId)
{
    D2EventTimerStrc* pEventTimer = pUnit->pEventTimers;
    while (pEventTimer)
    {
        D2EventTimerStrc* pNextTimer = pEventTimer->pNext;
        if (pEventTimer->nEventType == nEventType && pEventTimer->nCustomId == nCustomId)
        {
            sub_00000001402EB5B0(pGame, pEventTimer);
        }
        pEventTimer = pNextTimer;
    }
}

inline D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pGame;
}

// Puts a skill on one of a unit's hands, tells a player's client, and ends the right hand's old aura or starts the new one.
// After Iblis-Codex's D2GAME_AssignSkill.
// 0x0000000140368060
void D2GAME_AssignSkill(D2UnitStrc* pUnit, int bLeftSkill, int nSkillId, int nOwnerGUID)
{
    if (nSkillId == 5)
    {
        return;
    }

    if (!bLeftSkill && STATES_CheckState(pUnit, 0x55))
    {
        sub_00000001402554A0(pUnit, 0x55, 0);
    }

    D2SkillStrc* pSkill = sub_0000000140248AB0(pUnit, nSkillId, nOwnerGUID);
    if (!pSkill)
    {
        return;
    }

    D2SkillStrc* pRightSkill = nullptr;
    if (bLeftSkill)
    {
        sub_0000000140249320(pUnit, nSkillId, nOwnerGUID);
    }
    else
    {
        pRightSkill = UNITS_GetRightSkill(pUnit);
        sub_00000001402493E0(pUnit, nSkillId, nOwnerGUID);
    }

    nOwnerGUID = -1;
    if (pSkill->nOwnerGUID != -1)
    {
        nOwnerGUID = pSkill->nOwnerGUID;
    }

    if ((!pUnit ? 6 : pUnit->dwUnitType) == 0)
    {
        D2GAME_PACKETS_SendPacket0x23(UnitGetClient(pUnit), static_cast<unsigned char>(!pUnit ? 6 : pUnit->dwUnitType), !pUnit ? -1 : pUnit->dwUnitId, static_cast<unsigned char>(bLeftSkill), static_cast<short>(nSkillId), nOwnerGUID);
    }

    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    if (!bLeftSkill)
    {
        if (pRightSkill)
        {
            Record_1401B7560* pRightSkillsTxtRecord = sub_0000000140067390(nDataSet, pRightSkill->pSkillsTxt->nSkillId);
            if (pRightSkillsTxtRecord && (pRightSkillsTxtRecord->nFlags[0] & 0x20))
            {
                const short nState = pRightSkillsTxtRecord->nAuraState;
                if (STATES_IsValid(nDataSet, nState))
                {
                    D2StatListStrc* pStatList = sub_000000014020EC20(pUnit, nState);
                    if (pStatList)
                    {
                        STATLIST_ExpireUnitStatList(pUnit, pStatList);
                        if (pStatList->dwFlags >= 0)
                        {
                            STATLIST_FreeStatList(nDataSet, pStatList);
                        }
                    }

                    sub_00000001402554A0(pUnit, pRightSkillsTxtRecord->nAuraState, 0);
                }

                D2GAME_EVENTS_Delete(SUNIT_GetGameFromUnit(pUnit), pUnit, 8, -1);
            }
        }

        if (sub_0000000140067390(nDataSet, nSkillId)->nFlags[0] & 0x20)
        {
            sub_00000001403678D0(SUNIT_GetGameFromUnit(pUnit), pUnit, nSkillId);
        }
    }
}
