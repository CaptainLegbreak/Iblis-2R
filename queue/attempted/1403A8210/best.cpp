// From Iblis-Codex PLRSAVE2_InitializeStats (1.14d 0x0056AF80, Source/D2Game/PLAYER/PlrSave2.cpp), made x64 for D2R.
#include "D2Assert.h"

struct StatRecord;
struct StatList;
struct D2SkillStrc
{
    char unk0x00[0x44];
    int nOwnerGUID;                         // 0x44
};

struct D2HotKeyStrc
{
    short nSkillId;                         // 0x00
    unsigned char nHand;                    // 0x02
    char unk0x03;
    int nItemIndex;                         // 0x04
};

struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char unk0x004[0x51C];
    D2HotKeyStrc tHotKeys[16];              // 0x520
    unsigned char nWeaponSwitch;            // 0x5A0
};

struct D2PlayerDataStrc
{
    char unk0x00[0xC4];
    int nRightSkillId;                      // 0xC4
    int nLeftSkillId;                       // 0xC8
    int nRightSkillFlags;                   // 0xCC
    int nLeftSkillFlags;                    // 0xD0
    char unk0xD4[0x8];
    int nSwitchRightSkillFlags;             // 0xDC
    int nSwitchLeftSkillFlags;              // 0xE0
    char unk0xE4[0xC];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char unk0x0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char unk0x18[0x70];
    StatList* stats;                        // 0x88
    char unk0x90[0x12D];
    unsigned char nVersion;                 // 0x1BD
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2ExperienceTxt
{
    int dwClass[9];
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1500];
    D2ExperienceTxt* pExperienceTxt;        // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};

#pragma pack(push, 1)
struct D2GSPacketServer23
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned int dwUnitGUID;                // 0x02
    unsigned char bLeft;                    // 0x06
    unsigned short nSkillId;                // 0x07
    int nOwnerGUID;                         // 0x09
};
#pragma pack(pop)

extern char g_0000000141A04A30[];   // 0x0000000141A04A30
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250EA0(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
int STATLIST_GetMaxStaminaFromUnit(D2UnitStrc* pUnit);   // 0x00000001402562D0
int sub_0000000140283BB0(D2UnitStrc* pUnit);   // 0x0000000140283BB0
D2SkillStrc* sub_000000014028FAC0(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x000000014028FAC0
void sub_0000000140290290(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x0000000140290290
void sub_000000014035FA10(D2ClientStrc* pClient);   // 0x000000014035FA10
int sub_00000001403A8070(D2GameStrc* pGame, D2UnitStrc* pUnit, int nItemIndex);   // 0x00000001403A8070
void sub_00000001403B3D90(D2UnitStrc* pUnit, int bLeft, int nSkillId, int nOwnerGUID);   // 0x00000001403B3D90

// The helpers below have no call here: the link inlined them (bodies after Iblis-Codex).
inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStatId);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStatId);
    if (!pRecord)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    return sub_0000000140250EA0(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline void UNITS_SetInventoryGold(D2UnitStrc* pUnit, int nGold)
{
    if (nGold < 0 || (pUnit->dwUnitType == 0 && nGold > sub_0000000140283BB0(pUnit)))
        STATLIST_SetUnitStat(pUnit, 14, 0, 0);
    else
        STATLIST_SetUnitStat(pUnit, 14, nGold, 0);
}

inline void D2GAME_SendPacket(D2ClientStrc* pClient, void* pPacket, int nSize)
{
    sub_000000014035FA10(pClient);
    StringRange_14035EB80 tRange = { (const char*)pPacket, (const char*)pPacket + nSize };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
}

inline void D2GAME_SendPacketToUnit(D2UnitStrc* pUnit, void* pPacket, int nSize)
{
    if (pUnit->dwUnitType == 0)
    {
        D2ClientStrc* pClient = pUnit->pPlayerData->pClient;
        if (pClient)
            D2GAME_SendPacket(pClient, pPacket, nSize);
    }
}

inline void D2GAME_PACKETS_SendPacket0x23(D2ClientStrc* pClient, unsigned char nUnitType, unsigned int dwUnitGUID, unsigned char bLeft, unsigned short nSkillId, int nOwnerGUID)
{
    D2GSPacketServer23 packet;
    packet.nHeader = 0x23;
    packet.nUnitType = nUnitType;
    packet.dwUnitGUID = dwUnitGUID;
    packet.bLeft = bLeft;
    packet.nSkillId = nSkillId;
    packet.nOwnerGUID = nOwnerGUID;
    if (pClient)
        D2GAME_SendPacket(pClient, &packet, sizeof(packet));
}

inline void D2GAME_AssignLeftSkill(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    if (nSkillId == 5)
        return;

    D2SkillStrc* pSkill = sub_000000014028FAC0(pUnit, nSkillId, nOwnerGUID);
    if (!pSkill)
        return;

    sub_0000000140290290(pUnit, nSkillId, nOwnerGUID);
    D2GSPacketServer23 packet;
    packet.nHeader = 0x23;
    packet.nUnitType = pUnit->dwUnitType;
    packet.dwUnitGUID = pUnit->dwUnitId;
    packet.bLeft = 1;
    packet.nSkillId = nSkillId;
    packet.nOwnerGUID = pSkill->nOwnerGUID != -1 ? pSkill->nOwnerGUID : -1;
    D2GAME_SendPacketToUnit(pUnit, &packet, sizeof(packet));
}

inline int DATATBLS_GetLevelThreshold(D2GameStrc* pGame, int nClass, int nLevel)
{
    if ((unsigned int)nClass > 7)
        nClass = 0;
    const unsigned char nVersion = pGame->nItemsTxtVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->pExperienceTxt[nLevel + 1].dwClass[(unsigned int)nClass];
}

// 0x00000001403A8210
void PLRSAVE2_InitializeStats(D2GameStrc* pGame, D2UnitStrc* pUnit, int nHitpoints, int nMana)
{
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pUnit);

    const int nGold = STATLIST_UnitGetStatValue(pUnit, 14, 0);
    if (nGold < 0 || nGold > sub_0000000140283BB0(pUnit))
        UNITS_SetInventoryGold(pUnit, 0);

    const unsigned int nGoldBank = STATLIST_UnitGetStatValue(pUnit, 15, 0);
    if (nGoldBank > 2500000)
        STATLIST_SetUnitStat(pUnit, 15, 0, 0);

    const int nMaxStamina = STATLIST_GetMaxStaminaFromUnit(pUnit);
    STATLIST_SetUnitStat(pUnit, 10, nMaxStamina, 0);

    for (int i = 0; i < 16; ++i)
    {
        int nSkillId;
        int nHand;
        int nItemIndex;
        if (pClient)
        {
            nSkillId = pClient->tHotKeys[i].nSkillId;
            nHand = pClient->tHotKeys[i].nHand;
            nItemIndex = pClient->tHotKeys[i].nItemIndex;
        }
        if (nItemIndex)
        {
            nItemIndex = sub_00000001403A8070(pGame, pUnit, nItemIndex);
            if (pClient)
            {
                pClient->tHotKeys[i].nSkillId = nSkillId;
                pClient->tHotKeys[i].nHand = nHand;
                pClient->tHotKeys[i].nItemIndex = nItemIndex;
            }
        }
    }

    if (pPlayerData->nLeftSkillFlags)
        pPlayerData->nLeftSkillFlags = sub_00000001403A8070(pGame, pUnit, pPlayerData->nLeftSkillFlags);
    if (pPlayerData->nRightSkillFlags)
        pPlayerData->nRightSkillFlags = sub_00000001403A8070(pGame, pUnit, pPlayerData->nRightSkillFlags);
    if (pPlayerData->nSwitchLeftSkillFlags)
        pPlayerData->nSwitchLeftSkillFlags = sub_00000001403A8070(pGame, pUnit, pPlayerData->nSwitchLeftSkillFlags);
    if (pPlayerData->nSwitchRightSkillFlags)
        pPlayerData->nSwitchRightSkillFlags = sub_00000001403A8070(pGame, pUnit, pPlayerData->nSwitchRightSkillFlags);

    if (pPlayerData->nLeftSkillId)
        D2GAME_AssignLeftSkill(pUnit, pPlayerData->nLeftSkillId, pPlayerData->nLeftSkillFlags);

    if (pPlayerData->nRightSkillId)
        sub_00000001403B3D90(pUnit, 0, pPlayerData->nRightSkillId, pPlayerData->nRightSkillFlags);

    if (!nHitpoints)
    {
        STATLIST_SetUnitStat(pUnit, 6, STATLIST_UnitGetStatValue(pUnit, 7, 0), 0);
        nMana = STATLIST_UnitGetStatValue(pUnit, 9, 0);
    }
    else
    {
        const int nMaxHp = STATLIST_UnitGetStatValue(pUnit, 7, 0);
        STATLIST_SetUnitStat(pUnit, 6, nHitpoints < nMaxHp ? nHitpoints : nMaxHp, 0);
        const int nMaxMana = STATLIST_UnitGetStatValue(pUnit, 9, 0);
        nMana = nMana < nMaxMana ? nMana : nMaxMana;
    }
    STATLIST_SetUnitStat(pUnit, 8, nMana, 0);

    STATLIST_SetUnitStat(pUnit, 68, 100, 0);
    STATLIST_SetUnitStat(pUnit, 67, 100, 0);
    STATLIST_SetUnitStat(pUnit, 69, 100, 0);
    STATLIST_SetUnitStat(pUnit, 30, DATATBLS_GetLevelThreshold(pGame, pUnit->dwClassId, STATLIST_GetUnitBaseStat(pUnit, 12, 0)), 0);

    if (pClient->nWeaponSwitch)
    {
        unsigned char nHeader = 0x97;
        D2GAME_SendPacket(pClient, &nHeader, sizeof(nHeader));
    }
}
