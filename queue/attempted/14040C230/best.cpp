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
    char pad[0x2e4];
    unsigned char connected;    // 0x2E8
};
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

struct PlayerData_14040C230
{
    char unk00[0xF0];
    Target_14035EB80* pTarget;  // 0xF0
};
struct D2UnitStrc
{
    int nType;                          // 0x000
    char unk004[0xC];
    PlayerData_14040C230* pPlayerData;  // 0x010
    char unk018[0xB2 - 0x18];
    short nMode;                        // 0x0B2
    char unk0B4[4];
    D2UnitStrc* pTargetUnit;            // 0x0B8
    char unk0C0[0x124 - 0xC0];
    unsigned int nFlags;                // 0x124
};
void sub_00000001402AA2B0(D2UnitStrc* unit);   // 0x00000001402AA2B0

struct Node_14040C230
{
    int nType;                          // 0x000
    char unk004[0x1E];
    unsigned char bActive;              // 0x022
    char unk023[0x310 - 0x23];
    Node_14040C230* pNext;              // 0x310
};
struct Game_14040C230
{
    char unk0000[0x21D8];
    Node_14040C230** ppNodes;           // 0x21D8
};

#pragma pack(push, 1)
struct Packet53_14040C230
{
    unsigned char command;
    unsigned long long value;
    unsigned char tail;
};
#pragma pack(pop)
struct Header_14040C230
{
    unsigned char nCommand;             // 0x00
    unsigned char nArg;                 // 0x01
    unsigned char nKind;                // 0x02
    unsigned char n03;                  // 0x03
};
struct Message_14040C230
{
    Header_14040C230 tHeader;           // 0x00
    short n04;                          // 0x04
};

inline Node_14040C230* FindNode(Game_14040C230* pGame, int nType)
{
    if (pGame->ppNodes)
    {
        for (Node_14040C230* pNode = *pGame->ppNodes; pNode; pNode = pNode->pNext)
        {
            if (pNode->nType == nType)
                return pNode;
        }
    }
    return nullptr;
}

// 0x000000014040C230
int sub_000000014040C230(Game_14040C230* pGame, D2UnitStrc* pUnit)
{
    Target_14035EB80* pTarget = nullptr;
    if (pUnit && pUnit->nType == 0)
        pTarget = pUnit->pPlayerData->pTarget;
    D2_ASSERT(pTarget);
    if (pTarget->connected == 1)
    {
        StringRange_14035EB80 range;
        {
            Packet53_14040C230 packet;
            packet.command = 0x53;
            packet.value = 5;
            packet.tail = 1;
            sub_000000014035FA10(pTarget);
            range.pBegin = reinterpret_cast<const char*>(&packet);
            range.pEnd = reinterpret_cast<const char*>(&packet) + sizeof(packet);
            reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &range);
        }
        {
            Message_14040C230 tMessage;
            Header_14040C230& tHeader = tMessage.tHeader;
            reinterpret_cast<int&>(tHeader) = 0;
            tHeader.nCommand = 0x5D;
            tHeader.nArg = 0x0A;
            tHeader.nKind = 0x10;
            // non-original: the header is copied onto itself; the original built it in a slot shared with the message
            volatile int& rHeader = reinterpret_cast<volatile int&>(tHeader);
            rHeader = rHeader;
            tMessage.n04 = 0;
            sub_000000014035FA10(pTarget);
            range.pBegin = reinterpret_cast<const char*>(&tMessage);
            range.pEnd = reinterpret_cast<const char*>(&tMessage) + sizeof(tMessage);
            reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &range);
        }
        Node_14040C230* pFound = FindNode(pGame, 10);
        if (!pFound->bActive)
        {
            pUnit->pTargetUnit = pUnit;
            pUnit->nMode = 0x38;
            sub_00000001402AA2B0(pUnit);
            pUnit->nFlags |= 0x400;
        }
    }
    return 0;
}
