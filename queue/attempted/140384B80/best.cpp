// Iblis-Codex PLRMODE_SendPlayerUpdates (1.14d 0x00580860, Source/D2Game/PLAYER/PlrModes.cpp), made x64.
#include "D2Assert.h"

struct D2GameStrc
{
    char aUnk000[0x170];
    int nGameFrame;                         // 0x170
};
struct D2UnitStrc;
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x298];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char pad2A4[0x04];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char pad2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char pad2E8[0x224];
    int nNextFrame;                         // 0x50C
    unsigned int dwFlags;                   // 0x510
};
struct D2PlayerDataStrc
{
    char aUnk00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2SkillsTxt
{
    char aUnk00[0x28];
    unsigned char nFlags28;                 // 0x28
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
};
struct D2SkillListStrc
{
    char aUnk00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct D2StatListStrc
{
    char aUnk00[0x1C];
    unsigned int dwFlags;                   // 0x1C
};
struct D2PathStrc
{
    char aUnk00[0x2];
    unsigned short wPosX;                   // 0x02
    char aUnk04[0x2];
    unsigned short wPosY;                   // 0x06
    char aUnk08[0x8];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    int dwAnimMode;                         // 0x0C
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char aUnk18[0x20];
    D2PathStrc* pPath;                      // 0x38
    char aUnk40[0x48];
    D2StatListStrc* pStatListEx;            // 0x88
    char aUnk90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char aUnk108[0x8];
    unsigned char nKnockback;               // 0x110
    char aUnk111[0x13];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagEx;                  // 0x128
};
struct D2PlayerModeStrc
{
    void (*pfnSend)(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient);
    void* pUnused;
};
extern D2PlayerModeStrc g_00000001419F0210[];   // 0x00000001419F0210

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
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

#pragma pack(push, 1)
struct D2GSPacketSrv0D
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned int dwUnitId;                  // 0x02
    unsigned char nUnk6;                    // 0x06
    unsigned short wX;                      // 0x07
    unsigned short wY;                      // 0x09
    unsigned char nKnockback;               // 0x0B
    unsigned char nLife;                    // 0x0C
};
#pragma pack(pop)

void sub_0000000140254F10(D2UnitStrc* pUnit, D2UnitStrc* pOther, int nStat);   // 0x0000000140254F10
int sub_0000000140281450(D2UnitStrc* pUnit);   // 0x0000000140281450
int sub_000000014029D4E0(D2UnitStrc* pUnit);   // 0x000000014029D4E0
void sub_000000014035A650(D2ClientStrc* pClient, short n2, unsigned char nUnitType, int nUnitId, short nX, short nY, int bFlagA, int bFlagB);   // 0x000000014035A650
void sub_000000014035D760(D2ClientStrc* pClient, D2UnitStrc* pUnit);   // 0x000000014035D760
void sub_000000014035D800(D2ClientStrc* pClient, D2UnitStrc* pUnit);   // 0x000000014035D800
void sub_000000014035FA10(D2ClientStrc* pClient);   // 0x000000014035FA10
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
void sub_00000001403B9E40(D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x00000001403B9E40
void sub_00000001403BA4B0(D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x00000001403BA4B0
void sub_00000001403BA6F0(D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x00000001403BA6F0
void sub_00000001403BA8E0(D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x00000001403BA8E0
void sub_00000001403BB070(D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x00000001403BB070

// Clients.cpp, inlined by LTCG
inline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

// Units.cpp, inlined by LTCG
inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nX;
    default:
        return pUnit->pPath ? pUnit->pPath->wPosX : 0;
    }
}

// Units.cpp, inlined by LTCG
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nY;
    default:
        return pUnit->pPath ? pUnit->pPath->wPosY : 0;
    }
}

// PlrMsg.cpp, inlined by LTCG
inline void PLRMSG_SendUnitPosition(D2UnitStrc* pUnit, D2ClientStrc* pClient)
{
    int bFlagA = 1;
    int bFlagB = 0;
    if (pUnit->dwFlagEx & 0x40000000)
    {
        bFlagA = 0;
        bFlagB = 1;
    }
    else if (pUnit->pSkills && pUnit->pSkills->pUsedSkill && pUnit->pSkills->pUsedSkill->pSkillsTxt && (pUnit->pSkills->pUsedSkill->pSkillsTxt->nFlags28 & 0x40))
    {
        bFlagA = 0;
    }

    const short nY = UNITS_GetYPosition(pUnit);
    const short nX = UNITS_GetXPosition(pUnit);
    if (pUnit->dwUnitType == 0 && pUnit->pPlayerData->pClient == pClient)
        pClient->nNextFrame = pClient->pGame->nGameFrame + 15;
    sub_000000014035A650(pClient, 0, (unsigned char)pUnit->dwUnitType, pUnit->dwUnitId, nX, nY, bFlagA, bFlagB);
}

// PlrMsg.cpp, inlined by LTCG
inline void PLRMSG_SendUnitMode(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient)
{
    if (g_00000001419F0210[pUnit->dwAnimMode].pfnSend)
        g_00000001419F0210[pUnit->dwAnimMode].pfnSend(pGame, pUnit, pClient);
}

// PlrMsg.cpp, inlined by LTCG
inline void PLRMSG_SendKnockbackStatus(D2UnitStrc* pUnit, D2ClientStrc* pClient)
{
    const unsigned char nKnockback = pUnit->nKnockback;
    const unsigned char nLife = (unsigned char)sub_0000000140281450(pUnit);
    D2GSPacketSrv0D packet;
    packet.nHeader = 0x0D;
    packet.nUnitType = 0;
    packet.dwUnitId = pUnit->dwUnitId;
    packet.nUnk6 = 0x13;
    packet.wX = UNITS_GetXPosition(pUnit);
    packet.wY = UNITS_GetYPosition(pUnit);
    packet.nKnockback = nKnockback;
    packet.nLife = nLife;
    sub_000000014035FA10(pClient);
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&packet), reinterpret_cast<const char*>(&packet) + sizeof(packet) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
}

// 0x0000000140384B80
void PLRMODE_SendPlayerUpdates(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2ClientStrc* pClient, int bSkipInventory)
{
    D2UnitStrc* pOtherPlayer = CLIENTS_GetPlayerFromClient(pClient);
    if (pPlayer && (pPlayer->dwFlagEx & 0x10000))
        PLRMSG_SendUnitPosition(pPlayer, pClient);

    if (!bSkipInventory && pPlayer && (pPlayer->dwFlagEx & 1))
    {
        sub_000000014035D760(pClient, pPlayer);
        sub_000000014035D800(pClient, pPlayer);
    }

    if (pPlayer && (pPlayer->dwFlags & 1))
        PLRMSG_SendUnitMode(pGame, pPlayer, pClient);

    sub_00000001403BB070(pPlayer, pClient);

    if (pPlayer)
    {
        if (pPlayer->dwFlags & 0x400)
            sub_00000001403BA8E0(pPlayer, pClient);

        if (pPlayer->dwFlags & 0x100)
            sub_00000001403BA6F0(pPlayer, pClient);

        if (pPlayer->dwFlags & 0x8000)
            PLRMSG_SendKnockbackStatus(pPlayer, pClient);
    }

    if (sub_000000014029D4E0(pPlayer))
        sub_00000001403B9E40(pPlayer, pClient);

    if (pPlayer && pPlayer->pStatListEx && (pPlayer->pStatListEx->dwFlags & 0x100))
        sub_00000001403BA4B0(pPlayer, pClient);

    sub_0000000140254F10(pPlayer, pOtherPlayer, 67);
    sub_0000000140254F10(pPlayer, pOtherPlayer, 68);
    sub_0000000140254F10(pPlayer, pOtherPlayer, 12);
    sub_0000000140254F10(pPlayer, pOtherPlayer, 0);
    sub_0000000140254F10(pPlayer, pOtherPlayer, 2);
}
