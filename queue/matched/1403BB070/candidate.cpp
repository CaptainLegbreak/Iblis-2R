// iblis: std:c++17
#include "D2Assert.h"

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
struct Target_14035EB80
{
    int nId;
};
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
template<class T>
inline void D2GAME_SendPacket(Target_14035EB80* pTarget, const T& tPacket)
{
    if (!pTarget)
        return;
    sub_000000014035FA10(pTarget);
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
}
struct D2UnitStrc;
struct D2GameStrc;
struct D2ClientStrc
{
    Target_14035EB80 tTarget;               // 0x000
    char unk0x004[0x298];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char unk0x2A4[0x4];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char unk0x2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char unk0x2E8[0x228];
    unsigned char nFlags;                   // 0x510
};
// What a unit has to tell the clients near it, one kind per header.
struct D2UnitPacketStrc
{
    D2UnitPacketStrc* pNext;                // 0x00
    unsigned char nHeader;                  // 0x08
    char unk0x09[0x7];
    union
    {
        struct
        {
            unsigned short wSkill;          // 0x10
            unsigned char nParam;           // 0x12
            unsigned char nUnitType;        // 0x13
            int nUnitId;                    // 0x14
            unsigned char nSkillLevel;      // 0x18
        } p99;
        struct
        {
            unsigned short wSkill;          // 0x10
            unsigned char nParam;           // 0x12
            char unk0x13;
            unsigned short wX;              // 0x14
            unsigned short wY;              // 0x16
            unsigned char nSkillLevel;      // 0x18
        } p9A;
        struct
        {
            int unk0x10;
            unsigned short nStatId;         // 0x14
            short unk0x16;
            unsigned int dwValue;           // 0x18
            int nFullValue;                 // 0x1C
        } pStat;
        struct
        {
            unsigned short nMonStatsId;     // 0x10
        } pA4;
        struct
        {
            unsigned char nUnitType;        // 0x10
            char unk0x11;
            unsigned short nSkillId;        // 0x12
            unsigned short nSkillLevel;     // 0x14
            short unk0x16;
            unsigned char nTargetType;      // 0x18
            char unk0x19[0x3];
            int nTargetGUID;                // 0x1C
            unsigned char nParam;           // 0x20
            char unk0x21[0x3];
            int nSeed;                      // 0x24
            int nX;                         // 0x28
            int nY;                         // 0x2C
        } pA3;
        struct
        {
            unsigned char nUnitType;        // 0x10
            char unk0x11[0x3];
            int nUnitId;                    // 0x14
            unsigned char nUnitLife;        // 0x18
        } pAB;
        struct
        {
            int n10;                        // 0x10
            int n14;                        // 0x14
            unsigned char n18;              // 0x18
            char unk0x19[0x3];
            int n1C;                        // 0x1C
            int n20;                        // 0x20
            unsigned char n24;              // 0x24
        } pAD;
        struct
        {
            unsigned char nUnitType;        // 0x10
            char unk0x11[0x3];
            int nUnitId;                    // 0x14
            unsigned short nSkillId;        // 0x18
            short unk0x1A;
            int nValue;                     // 0x1C
        } pA5;
        struct
        {
            int dwParam;                    // 0x10
            unsigned short wParam;          // 0x14
            unsigned char nParam;           // 0x16
        } p23;
        struct
        {
            unsigned short nSkillId;        // 0x10
            unsigned char nSkillLevel;      // 0x12
            unsigned char nBonus;           // 0x13
        } p21;
    };
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x40];
    unsigned int dwFlags;                   // 0x48
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char unk0x10[0x28];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x038
        D2DynamicPathStrc* pDynamicPath;    // 0x038
    };
    char unk0x40[0x98];
    D2GameStrc* pGame;                      // 0x0D8
    char unk0xE0[0x88];
    D2UnitPacketStrc* pFirstPacket;         // 0x168
};
#pragma pack(push, 1)
struct D2GSPacketSrv23
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
    unsigned char nParam;                   // 0x06
    unsigned short wParam;                  // 0x07
    int dwParam;                            // 0x09
};
struct D2GSPacketSrv9A
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
    int nSkill;                             // 0x06
    unsigned char nParam;                   // 0x0A
    unsigned short wX;                      // 0x0B
    unsigned short wY;                      // 0x0D
    unsigned short wUnitX;                  // 0x0F
    unsigned short wUnitY;                  // 0x11
    unsigned short wSkillLevel;             // 0x13
};
struct D2GSPacketSrv9E
{
    unsigned char nHeader;                  // 0x00
    unsigned char nValue;                   // 0x01
    unsigned short nStatId;                 // 0x02
    int nUnitId;                            // 0x04
};
struct D2GSPacketSrv9F
{
    unsigned char nHeader;                  // 0x00
    unsigned short nStatId;                 // 0x01
    int nUnitId;                            // 0x03
    unsigned short nValue;                  // 0x07
};
struct D2GSPacketSrvA0
{
    unsigned char nHeader;                  // 0x00
    unsigned short nStatId;                 // 0x01
    int nUnitId;                            // 0x03
    unsigned int nValue;                    // 0x07
};
struct D2GSPacketSrvA3
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned short nSkillId;                // 0x02
    unsigned short nSkillLevel;             // 0x04
    unsigned char nTargetType;              // 0x06
    int nTargetGUID;                        // 0x07
    unsigned char nParam;                   // 0x0B
    int nSeed;                              // 0x0C
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct D2GSPacketSrvA4
{
    unsigned char nHeader;                  // 0x00
    unsigned short nMonStatsId;             // 0x01
};
struct D2GSPacketSrvAB
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
    unsigned char nUnitLife;                // 0x06
};
#pragma pack(pop)
struct D2UnitStrc_14035AA10;
int sub_000000014027DB30(D2UnitStrc* pUnit);   // 0x000000014027DB30
D2UnitStrc* sub_00000001403772D0(D2GameStrc*, int, int);   // 0x00000001403772D0
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bCheckHostile);   // 0x0000000140379B10
void sub_000000014035AA10(Target_14035EB80* t, D2UnitStrc_14035AA10* u, unsigned short id, int first, int last);   // 0x000000014035AA10
void sub_000000014035AB10(Target_14035EB80* pTarget, int nUnitId, int nUnitType, int n10, int n14, unsigned char n18, int n1C, int n20, unsigned char n24);   // 0x000000014035AB10
void sub_000000014035AE10(Target_14035EB80* target, unsigned char type, int id, unsigned short token, int value);   // 0x000000014035AE10
void sub_000000014035C020(Target_14035EB80* pTarget, D2UnitStrc* pUnit, unsigned short nSkillId, unsigned char nSkillLevel, int nBonus);   // 0x000000014035C020
void sub_000000014035DA60(Target_14035EB80* pClient, unsigned char nType, int nId, unsigned char nUnitType, int nUnitId, unsigned short nA, unsigned short nB, unsigned short nC, unsigned short nD, unsigned char nE, int nF);   // 0x000000014035DA60

inline int UNITS_GetX(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nStaticX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
inline int UNITS_GetY(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nStaticY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}
__forceinline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    if (pClient->nFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}
__forceinline int GAME_GetUnitTypeOrInvalid(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }
__forceinline int GAME_GetUnitGUID(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->id; }
inline Target_14035EB80* AsTarget(D2ClientStrc* pClient) { return reinterpret_cast<Target_14035EB80*>(pClient); }
__forceinline void sub_000000014035D980(Target_14035EB80* pClient, unsigned char nType, int nId, unsigned short nX, unsigned short nY, int nValue, unsigned short nA, unsigned short nB, unsigned short nC, unsigned char nFlags, int bAlternate)
{
    D2GSPacketSrv9A tPacket;
    tPacket.nHeader = bAlternate ? 0x9A : 0x4D;
    tPacket.nUnitType = nType;
    tPacket.nUnitId = nId;
    tPacket.wX = nX;
    tPacket.wY = nY;
    tPacket.nSkill = nValue;
    tPacket.wUnitX = nA;
    tPacket.wUnitY = nB;
    tPacket.nParam = nFlags;
    tPacket.wSkillLevel = nC;
    D2GAME_SendPacket(pClient, tPacket);
}
__forceinline void D2GAME_PACKETS_SendPacket0x9E_9F_A0(D2ClientStrc* pClient, D2UnitStrc* pUnit, unsigned short nStatId, unsigned int nValue)
{
    if (nValue < 0xFF)
    {
        D2GSPacketSrv9E tPacket;
        tPacket.nHeader = 0x9E;
        tPacket.nStatId = nStatId;
        tPacket.nUnitId = pUnit->id;
        tPacket.nValue = static_cast<unsigned char>(nValue);
        D2GAME_SendPacket(AsTarget(pClient), tPacket);
    }
    else if (nValue < 0xFFFF)
    {
        D2GSPacketSrv9F tPacket;
        tPacket.nHeader = 0x9F;
        tPacket.nStatId = nStatId;
        tPacket.nUnitId = pUnit->id;
        tPacket.nValue = static_cast<unsigned short>(nValue);
        D2GAME_SendPacket(AsTarget(pClient), tPacket);
    }
    else
    {
        D2GSPacketSrvA0 tPacket;
        tPacket.nHeader = 0xA0;
        tPacket.nStatId = nStatId;
        tPacket.nUnitId = pUnit->id;
        tPacket.nValue = nValue;
        D2GAME_SendPacket(AsTarget(pClient), tPacket);
    }
}
__forceinline void D2GAME_PACKETS_SendPacket0xA4(D2ClientStrc* pClient, unsigned short nMonStatsId)
{
    D2GSPacketSrvA4 tPacket;
    tPacket.nHeader = 0xA4;
    tPacket.nMonStatsId = nMonStatsId;
    D2GAME_SendPacket(AsTarget(pClient), tPacket);
}
__forceinline void D2GAME_PACKETS_SendPacket0xA3(D2ClientStrc* pClient, unsigned char nUnitType, unsigned short nSkillId, unsigned short nSkillLevel, unsigned char nTargetType, int nTargetGUID, unsigned char nParam, int nSeed, int nX, int nY)
{
    D2GSPacketSrvA3 tPacket = {};
    tPacket.nHeader = 0xA3;
    tPacket.nUnitType = nUnitType;
    tPacket.nSkillId = nSkillId;
    tPacket.nSkillLevel = nSkillLevel;
    tPacket.nTargetType = nTargetType;
    tPacket.nTargetGUID = nTargetGUID;
    tPacket.nParam = nParam;
    tPacket.nSeed = nSeed;
    tPacket.nX = nX;
    tPacket.nY = nY;
    D2GAME_SendPacket(AsTarget(pClient), tPacket);
}
__forceinline void D2GAME_PACKETS_SendPacket0xAB(D2ClientStrc* pClient, unsigned char nUnitType, int nUnitId, unsigned char nUnitLife)
{
    D2GSPacketSrvAB tPacket;
    tPacket.nHeader = 0xAB;
    tPacket.nUnitType = nUnitType;
    tPacket.nUnitId = nUnitId;
    tPacket.nUnitLife = nUnitLife;
    D2GAME_SendPacket(AsTarget(pClient), tPacket);
}
__forceinline void D2GAME_PACKETS_SendPacket0x23(D2ClientStrc* pClient, unsigned char nUnitType, int nUnitId, int nParam, unsigned short wParam, int dwParam)
{
    D2GSPacketSrv23 tPacket;
    tPacket.nHeader = 0x23;
    tPacket.nUnitType = nUnitType;
    tPacket.nUnitId = nUnitId;
    tPacket.nParam = static_cast<unsigned char>(nParam);
    tPacket.wParam = wParam;
    tPacket.dwParam = dwParam;
    D2GAME_SendPacket(AsTarget(pClient), tPacket);
}

// Sends a client everything a unit has queued for this frame.
// 0x00000001403BB070
void SUNITMSG_SendQueuedMessages(D2UnitStrc* pUnit, D2ClientStrc* pClient)
{
    for (D2UnitPacketStrc* pMsg = pUnit->pFirstPacket; pMsg; pMsg = pMsg->pNext)
    {
        switch (pMsg->nHeader)
        {
        case 0x99:
            sub_000000014035DA60(AsTarget(pClient), static_cast<unsigned char>(GAME_GetUnitTypeOrInvalid(pUnit)), GAME_GetUnitGUID(pUnit), pMsg->p99.nUnitType, pMsg->p99.nUnitId, pMsg->p99.wSkill, static_cast<unsigned short>(UNITS_GetX(pUnit)), static_cast<unsigned short>(UNITS_GetY(pUnit)), pMsg->p99.nSkillLevel, pMsg->p99.nParam, 1);
            break;
        case 0x9A:
            sub_000000014035D980(AsTarget(pClient), static_cast<unsigned char>(GAME_GetUnitTypeOrInvalid(pUnit)), GAME_GetUnitGUID(pUnit), pMsg->p9A.wX, pMsg->p9A.wY, pMsg->p9A.wSkill, static_cast<unsigned short>(UNITS_GetX(pUnit)), static_cast<unsigned short>(UNITS_GetY(pUnit)), pMsg->p9A.nSkillLevel, pMsg->p9A.nParam, 1);
            break;
        case 0x9E:
            D2GAME_PACKETS_SendPacket0x9E_9F_A0(pClient, pUnit, pMsg->pStat.nStatId, pMsg->pStat.dwValue);
            break;
        case 0xA1:
            sub_000000014035AA10(AsTarget(pClient), reinterpret_cast<D2UnitStrc_14035AA10*>(pUnit), pMsg->pStat.nStatId, pMsg->pStat.dwValue, pMsg->pStat.nFullValue);
            break;
        case 0xA4:
            D2GAME_PACKETS_SendPacket0xA4(pClient, pMsg->pA4.nMonStatsId);
            break;
        case 0xA3:
            D2GAME_PACKETS_SendPacket0xA3(pClient, pMsg->pA3.nUnitType, pMsg->pA3.nSkillId, pMsg->pA3.nSkillLevel, pMsg->pA3.nTargetType, pMsg->pA3.nTargetGUID, pMsg->pA3.nParam, pMsg->pA3.nSeed, pMsg->pA3.nX, pMsg->pA3.nY);
            break;
        case 0xAB:
            if (!sub_000000014027DB30(pUnit))
            {
                D2UnitStrc* pPlayer = CLIENTS_GetPlayerFromClient(pClient);
                if (pPlayer && sub_0000000140379B10(pPlayer->pGame, pPlayer, pUnit, true))
                    D2GAME_PACKETS_SendPacket0xAB(pClient, pMsg->pAB.nUnitType, pMsg->pAB.nUnitId, pMsg->pAB.nUnitLife);
            }
            break;
        case 0xAD:
            sub_000000014035AB10(AsTarget(pClient), GAME_GetUnitGUID(pUnit), GAME_GetUnitTypeOrInvalid(pUnit), pMsg->pAD.n10, pMsg->pAD.n14, pMsg->pAD.n18, pMsg->pAD.n1C, pMsg->pAD.n20, pMsg->pAD.n24);
            break;
        case 0xA5:
            sub_000000014035AE10(AsTarget(pClient), pMsg->pA5.nUnitType, pMsg->pA5.nUnitId, pMsg->pA5.nSkillId, pMsg->pA5.nValue);
            break;
        case 0x23:
            D2GAME_PACKETS_SendPacket0x23(pClient, static_cast<unsigned char>(GAME_GetUnitTypeOrInvalid(pUnit)), GAME_GetUnitGUID(pUnit), pMsg->p23.nParam, pMsg->p23.wParam, pMsg->p23.dwParam);
            break;
        case 0x21:
            sub_000000014035C020(AsTarget(pClient), pUnit, pMsg->p21.nSkillId, pMsg->p21.nSkillLevel, pMsg->p21.nBonus);
            break;
        }
    }
}
