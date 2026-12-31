#include "D2Assert.h"
#include <stdlib.h>

struct D2UnitStrc;
struct StatRecord;
struct StatList;
struct D2SkillStrc;
struct D2SkillListStrc
{
    char unk0x00[0x8];
    D2SkillStrc* pLeftSkill;                // 0x08
    D2SkillStrc* pRightSkill;               // 0x10
};
// What a client was last told about its player.
struct VitalsSync
{
    int nSkipped;                           // 0x00
    unsigned short nLife;                   // 0x04
    unsigned short nMana;                   // 0x06
    unsigned short nStamina;                // 0x08
    unsigned char nLifePercent;             // 0x0A
    unsigned char nManaPercent;             // 0x0B
    unsigned short nX;                      // 0x0C
    unsigned short nY;                      // 0x0E
    unsigned short nDeltaX;                 // 0x10
    unsigned short nDeltaY;                 // 0x12
    int nGold;                              // 0x14
    int nExperience;                        // 0x18
    bool bResend;                           // 0x1C
};
struct Target_140313930
{
    int nId;                                // 0x000
    char unk0x004[0x608 - 0x4];
    VitalsSync tVitals;                     // 0x608
    char unk0x628[0x690 - 0x628];
    unsigned int nValue;                    // 0x690
};
struct D2PlayerDataStrc
{
    char unk0x000[0xF0];
    Target_140313930* pClient;              // 0x0F0
    char unk0x0F8[0x204 - 0xF8];
    unsigned int n204;                      // 0x204
    unsigned int n208;                      // 0x208
};
struct VitalsPath
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x8];
    unsigned short wDestX;                  // 0x10
    unsigned short wDestY;                  // 0x12
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x10 - 0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x38 - 0x18];
    union
    {
        VitalsPath* pPath;                  // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x040[0x88 - 0x40];
    StatList* stats;                        // 0x088
    char unk0x090[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1BD - 0x108];
    unsigned char tableIndex;               // 0x1BD
};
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
    virtual void Send(int nClientId, StringRange_140313930* pData);
};
extern char g_0000000141915830[];   // 0x0000000141915830

StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
int GetTotal(StatList*, int, StatRecord*);   // 0x000000014020BB70
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x000000014020FA50
bool sub_000000014024AF50(D2UnitStrc* u, D2SkillStrc* s, int currentHP, int currentMana);   // 0x000000014024AF50
struct Unit;
unsigned char sub_00000001402F1120(Unit* pUnit);   // 0x00000001402F1120
unsigned char sub_00000001402F12A0(D2UnitStrc* pUnit);   // 0x00000001402F12A0
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
void sub_000000014030F6E0(Target_140313930* target, unsigned short id, unsigned value, unsigned short a);   // 0x000000014030F6E0
void D2GAME_PACKETS_SendPacket0x96_WalkVerify(Target_140313930* pTarget, unsigned short nStamina, unsigned short nX, unsigned short nY, unsigned char nDeltaX, unsigned char nDeltaY);   // 0x00000001403109E0
void SCMD_SendVitals(Target_140313930* pTarget, unsigned short nLife, unsigned short nMana, unsigned short nStamina, unsigned short nX, unsigned short nY, unsigned char nDeltaX, unsigned char nDeltaY, unsigned int n690);   // 0x0000000140310400
void sub_000000014030FCF0(Target_140313930* pTarget, unsigned short nLife, unsigned short nMana, unsigned short nStamina, unsigned char nLifePercent, unsigned char nManaPercent, unsigned short nX, unsigned short nY, unsigned char nDeltaX, unsigned char nDeltaY, unsigned int n690);   // 0x000000014030FCF0

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}
inline Target_140313930* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 0)
        return nullptr;
    return UNITS_GetPlayerData(pUnit)->pClient;
}
inline VitalsSync* CLIENTS_GetVitals(Target_140313930* pClient)
{
    D2_ASSERT(pClient);
    return &pClient->tVitals;
}
inline unsigned int CLIENTS_Get690(Target_140313930* pClient)
{
    return pClient ? pClient->nValue : 0;
}
__forceinline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStatList, (nStat << 16) + nLayer, pRecord);
}
inline D2SkillStrc* UNITS_GetLeftSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pLeftSkill;
}
inline D2SkillStrc* UNITS_GetRightSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pRightSkill;
}
// Whether the change of life or mana changes if the skill can be used.
inline int SkillUseChanges(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nOldLife, int nOldMana, int nLife, int nMana)
{
    int bChanges = 0;
    if (pUnit && pSkill)
        bChanges = sub_000000014024AF50(pUnit, pSkill, nOldLife, nOldMana) != sub_000000014024AF50(pUnit, pSkill, nLife, nMana);
    return bChanges;
}
inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nXPos;
        return 0;
    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nYPos;
        return 0;
    }
}
inline VitalsPath* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}
inline unsigned short PATH_GetTargetX(VitalsPath* pPath) { return pPath->wDestX; }
inline unsigned short PATH_GetTargetY(VitalsPath* pPath) { return pPath->wDestY; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }


inline void CLIENTS_Send(Target_140313930* pClient, const void* pPacket, unsigned long long nSize)
{
    if (!pClient)
        return;
    sub_00000001403147B0(pClient);
    StringRange_140313930 tRange = { (const char*)pPacket, (const char*)pPacket + nSize };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nId, &tRange);
}
#pragma pack(push, 1)
struct PacketAddByte
{
    unsigned char nCommand;                 // 0x00
    unsigned char nValue;                   // 0x01
};
struct PacketAddWord
{
    unsigned char nCommand;                 // 0x00
    unsigned short nValue;                  // 0x01
};
struct PacketSet
{
    unsigned char nCommand;                 // 0x00
    int nValue;                             // 0x01
};
#pragma pack(pop)
inline void SendGold(Target_140313930* pClient, int nGold, int nOldGold)
{
    const int nAdded = nGold - nOldGold;
    if (nAdded > 0 && nAdded < 0xFF)
    {
        PacketAddByte tPacket;
        tPacket.nCommand = 0x19;
        tPacket.nValue = (unsigned char)nAdded;
        CLIENTS_Send(pClient, &tPacket, sizeof(tPacket));
    }
    else
        sub_000000014030F6E0(pClient, 14, nGold, 0);
}
inline void SendExperience(Target_140313930* pClient, int nExperience, int nOldExperience)
{
    const int nAdded = nExperience - nOldExperience;
    if (nAdded < 0 || nAdded >= 0xFFFF)
    {
        PacketSet tPacket;
        tPacket.nCommand = 0x1C;
        tPacket.nValue = nExperience;
        CLIENTS_Send(pClient, &tPacket, sizeof(tPacket));
    }
    else if (nAdded < 0xFF)
    {
        PacketAddByte tPacket;
        tPacket.nCommand = 0x1A;
        tPacket.nValue = (unsigned char)nAdded;
        CLIENTS_Send(pClient, &tPacket, sizeof(tPacket));
    }
    else
    {
        PacketAddWord tPacket;
        tPacket.nCommand = 0x1B;
        tPacket.nValue = (unsigned short)nAdded;
        CLIENTS_Send(pClient, &tPacket, sizeof(tPacket));
    }
}

// Tells a player's client the life, mana, stamina, place, gold and experience of a unit where they changed since the
// last time, and remembers what was sent.
// 0x00000001402F14D0
int sub_00000001402F14D0(D2UnitStrc* pUnit, D2UnitStrc* pPlayer, int bForce)
{
    if (!pPlayer || !pUnit)
        return 0;
    Target_140313930* pClient = UNITS_GetClient(pPlayer);
    if (!pClient)
        return 0;
    VitalsSync* pSync = CLIENTS_GetVitals(pClient);
    if (!pSync)
        return 0;
    const int nLife = STATLIST_UnitGetStatValue(pUnit, 6, 0) >> 8;
    const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit) >> 8;
    if (nMaxLife <= 0)
        return 0;
    const int nMana = STATLIST_UnitGetStatValue(pUnit, 8, 0) >> 8;
    bool bSend = bForce ? true : false;
    if (!bSend)
        bSend = abs(pSync->nLife - nLife) * 100 / nMaxLife >= 10 || (nLife == 0 && pSync->nLife != 0);
    if (!bSend)
        bSend = nMana < pSync->nMana / 2;
    if (!bSend)
    {
        const int nOldLife = pSync->nLife << 8;
        const int nOldMana = pSync->nMana << 8;
        const int nNewLife = nLife << 8;
        const int nNewMana = nMana << 8;
        bSend = SkillUseChanges(pUnit, UNITS_GetLeftSkill(pUnit), nOldLife, nOldMana, nNewLife, nNewMana)
            || SkillUseChanges(pUnit, UNITS_GetRightSkill(pUnit), nOldLife, nOldMana, nNewLife, nNewMana);
    }
    if (!bSend)
        return 0;
    const unsigned short nX = UNITS_GetXPosition(pUnit);
    const unsigned short nY = UNITS_GetYPosition(pUnit);
    unsigned char nDeltaX = 0;
    unsigned char nDeltaY = 0;
    VitalsPath* pPath = UNITS_GetDynamicPath(pUnit);
    if (pPath)
    {
        nDeltaX = nX - PATH_GetTargetX(pPath);
        nDeltaY = nY - PATH_GetTargetY(pPath);
    }
    unsigned int n690 = CLIENTS_Get690(UNITS_GetClient(pUnit));
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pUnit);
    if (pPlayerData)
    {
        n690 = Max(n690, pPlayerData->n204);
        n690 = Max(n690, pPlayerData->n208);
    }
    const int nStamina = STATLIST_UnitGetStatValue(pUnit, 10, 0) >> 8;
    const int nGold = STATLIST_UnitGetStatValue(pUnit, 14, 0);
    const int nExperience = STATLIST_UnitGetStatValue(pUnit, 13, 0);
    const unsigned char nLifePercent = sub_00000001402F1120((Unit*)pUnit);
    const unsigned char nManaPercent = sub_00000001402F12A0(pUnit);
    int bSent = 0;
    if (pSync->nLifePercent != nLifePercent || pSync->nManaPercent != nManaPercent)
    {
        sub_000000014030FCF0(pClient, nLife, nMana, nStamina, nLifePercent, nManaPercent, nX, nY, nDeltaX, nDeltaY, n690);
        bSent = 1;
    }
    else if (pSync->nLife != (unsigned short)nLife || pSync->nMana != (unsigned short)nMana || pSync->bResend)
    {
        SCMD_SendVitals(pClient, nLife, nMana, nStamina, nX, nY, nDeltaX, nDeltaY, n690);
        bSent = 1;
    }
    else if (pSync->nStamina != (unsigned short)nStamina
        || (pSync->nSkipped > 3 && (abs(pSync->nX - (unsigned short)nX) >= 2 || abs(pSync->nY - (unsigned short)nY) >= 2)))
    {
        D2GAME_PACKETS_SendPacket0x96_WalkVerify(pClient, nStamina, nX, nY, nDeltaX, nDeltaY);
        bSent = 1;
    }
    if (bSent)
    {
        pSync->nX = nX;
        pSync->nY = nY;
        pSync->nDeltaX = nDeltaX;
        pSync->nDeltaY = nDeltaY;
        pSync->nSkipped = 0;
    }
    else
        ++pSync->nSkipped;
    if (nGold != pSync->nGold)
    {
        SendGold(pClient, nGold, pSync->nGold);
        pSync->nGold = nGold;
    }
    if (nExperience != pSync->nExperience)
    {
        SendExperience(pClient, nExperience, pSync->nExperience);
        pSync->nExperience = nExperience;
    }
    pSync->nLife = nLife;
    pSync->nMana = nMana;
    pSync->nStamina = nStamina;
    pSync->nLifePercent = nLifePercent;
    pSync->nManaPercent = nManaPercent;
    pSync->bResend = false;
    return 1;
}
