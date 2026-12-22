// Sends a unit's hover text to a client as an overhead chat message, unless one of the two players mutes the other;
// with no unit or no hover text it sends packet 0x76, which takes the text away.
#include "D2Assert.h"
#include <string.h>

struct D2GameStrc;
struct D2HoverTextStrc
{
    char unk0x00[0x08];
    unsigned char nLangId;                  // 0x08
    char unk0x09[0x0F];
    char szText[0x100];                     // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x04];
    int id;                                 // 0x08
    char unk0x0C[0xEC];
    D2HoverTextStrc* pHoverText;            // 0xF8
};
struct Node_14037EA50
{
    unsigned nUnitId;                       // 0x00
    int nFlags;                             // 0x04
};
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
    char pad2E8[0x228];
    unsigned int dwFlags;                   // 0x510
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
    virtual void Send(int nTarget, StringRange_14035EB80* pName);   // 0x28
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
struct Target_14035EB80;

#pragma pack(push, 1)
struct Message_14035C500
{
    unsigned char nCommand;                 // 0x00
    unsigned char n01;                      // 0x01
    unsigned char n02;                      // 0x02
    unsigned char n03;                      // 0x03
    unsigned int n04;                       // 0x04
    unsigned char n08;                      // 0x08
    unsigned char n09;                      // 0x09
    char szName[0x3D];                      // 0x0A
    char szMessage[0x100];                  // 0x47
};
struct Packet_1403BA6F0
{
    unsigned char nCommand;                 // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
};
#pragma pack(pop)

D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0
Node_14037EA50* sub_000000014037EA50(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x000000014037EA50
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
void sub_000000014035C500(Target_14035EB80* pClient, Message_14035C500* pMessage);   // 0x000000014035C500

__forceinline D2UnitStrc* GetPlayer(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}
__forceinline int CheckFlag(D2UnitStrc* pPlayer, D2UnitStrc* pOther, int nFlag)
{
    Node_14037EA50* pNode = sub_000000014037EA50(pPlayer, pOther);
    if (pPlayer == pOther || !pNode)
        return 0;
    return pNode->nFlags & nFlag;
}

inline int UnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline int UnitGUID(D2UnitStrc* pUnit) { return pUnit ? pUnit->id : -1; }
__forceinline void FillMessage(Message_14035C500* pMessage, unsigned char nCommand, unsigned char n01, unsigned char nLangId, unsigned char nUnitType, int nUnitId)
{
    pMessage->n04 = nUnitId;
    pMessage->n02 = nLangId;
    pMessage->n03 = nUnitType;
    pMessage->nCommand = nCommand;
    pMessage->n01 = n01;
    pMessage->n09 = 0;
    pMessage->szName[0] = 0;
    pMessage->n08 = 0;
}
__forceinline void FillPacket(Packet_1403BA6F0* pPacket, unsigned char nCommand, unsigned char nUnitType, int nUnitId)
{
    pPacket->nCommand = nCommand;
    pPacket->nUnitType = nUnitType;
    pPacket->nUnitId = nUnitId;
}

inline void SendPacket(D2ClientStrc* pClient, const Packet_1403BA6F0* pPacket)
{
    Packet_1403BA6F0 tCopy;
    memcpy(&tCopy, pPacket, sizeof(tCopy));
    if (pClient)
    {
        sub_000000014035FA10(reinterpret_cast<Target_14035EB80*>(pClient));
        StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tCopy), reinterpret_cast<const char*>(&tCopy) + sizeof(tCopy) };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
    }
}
inline void Remove(D2ClientStrc* pClient, D2UnitStrc* pUnit)
{
    Packet_1403BA6F0 tPacket;
    tPacket.nUnitType = (unsigned char)UnitType(pUnit);
    tPacket.nUnitId = UnitGUID(pUnit);
    tPacket.nCommand = 0x76;
    SendPacket(pClient, &tPacket);
}
// 0x00000001403BA6F0
void sub_00000001403BA6F0(D2UnitStrc* pUnit, D2ClientStrc* pClient)
{
    if (pUnit && pUnit->pHoverText)
    {
        D2HoverTextStrc* pHoverText = pUnit->pHoverText;
        D2_ASSERT(pClient);
        D2UnitStrc* pPlayer = GetPlayer(pClient);
        if (pPlayer && pUnit->dwUnitType == 0)
        {
            if (CheckFlag(pPlayer, pUnit, 4) || CheckFlag(pUnit, pPlayer, 2))
                return;
        }
        Message_14035C500 tMessage;
        tMessage.n04 = pUnit->id;
        tMessage.n03 = (unsigned char)UnitType(pUnit);
        tMessage.n02 = pHoverText->nLangId;
        tMessage.nCommand = 0x26;
        tMessage.n01 = 5;
        tMessage.n09 = 0;
        tMessage.szName[0] = 0;
        tMessage.n08 = 0;
        memset(tMessage.szMessage, 0, sizeof(tMessage.szMessage));
        strcpy(tMessage.szMessage, pHoverText->szText);
        sub_000000014035C500(reinterpret_cast<Target_14035EB80*>(pClient), &tMessage);
        return;
    }
    Remove(pClient, pUnit);
}
