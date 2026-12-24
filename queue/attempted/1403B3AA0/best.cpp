#include "D2Assert.h"

struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Target_140313930
{
    int nId;
    char pad[0x2e4];
    unsigned char connected;    // 0x2E8
};
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

struct PlayerData_1403B3AA0
{
    char unk00[0xF0];
    Target_140313930* pTarget;  // 0xF0
};
struct D2UnitStrc
{
    int nType;                          // 0x000
    char unk004[0xC];
    PlayerData_1403B3AA0* pPlayerData;  // 0x010
    char unk018[0xB2 - 0x18];
    short nMode;                        // 0x0B2
    char unk0B4[4];
    D2UnitStrc* pTargetUnit;            // 0x0B8
    char unk0C0[0x124 - 0xC0];
    unsigned int nFlags;                // 0x124
};
void sub_0000000140262540(D2UnitStrc* unit);   // 0x0000000140262540

struct Node_1403B3AA0
{
    int nType;                          // 0x000
    char unk004[0x1E];
    unsigned char bActive;              // 0x022
    char unk023[0x310 - 0x23];
    Node_1403B3AA0* pNext;              // 0x310
};
struct Game_1403B3AA0
{
    char unk0000[0x21D8];
    Node_1403B3AA0** ppNodes;           // 0x21D8
};

#pragma pack(push, 1)
struct Packet53_1403B3AA0
{
    unsigned char command;
    unsigned long long value;
    unsigned char tail;
};
#pragma pack(pop)
struct Header_1403B3AA0
{
    unsigned char nCommand;             // 0x00
    unsigned char nArg;                 // 0x01
    unsigned char nKind;                // 0x02
    unsigned char n03;                  // 0x03
};
struct Message_1403B3AA0
{
    Header_1403B3AA0 tHeader;           // 0x00
    short n04;                          // 0x04
};

inline Node_1403B3AA0* FindNode(Game_1403B3AA0* pGame, int nType)
{
    if (pGame->ppNodes)
    {
        for (Node_1403B3AA0* pNode = *pGame->ppNodes; pNode; pNode = pNode->pNext)
        {
            if (pNode->nType == nType)
                return pNode;
        }
    }
    return nullptr;
}

// 0x00000001403B3AA0
int sub_00000001403B3AA0(Game_1403B3AA0* pGame, D2UnitStrc* pUnit)
{
    Target_140313930* pTarget = nullptr;
    if (pUnit && pUnit->nType == 0)
        pTarget = pUnit->pPlayerData->pTarget;
    D2_ASSERT(pTarget);
    if (pTarget->connected == 1)
    {
        StringRange_140313930 range;
        {
            Packet53_1403B3AA0 packet;
            packet.command = 0x53;
            packet.value = 5;
            packet.tail = 1;
            sub_00000001403147B0(pTarget);
            range.pBegin = reinterpret_cast<const char*>(&packet);
            range.pEnd = reinterpret_cast<const char*>(&packet) + sizeof(packet);
            reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &range);
        }
        {
            Message_1403B3AA0 tMessage;
            Header_1403B3AA0& tHeader = tMessage.tHeader;
            reinterpret_cast<int&>(tHeader) = 0;
            tHeader.nCommand = 0x5D;
            tHeader.nArg = 0x0A;
            tHeader.nKind = 0x10;
            // non-original: the header is copied onto itself; the original built it in a slot shared with the message
            volatile int& rHeader = reinterpret_cast<volatile int&>(tHeader);
            rHeader = rHeader;
            tMessage.n04 = 0;
            sub_00000001403147B0(pTarget);
            range.pBegin = reinterpret_cast<const char*>(&tMessage);
            range.pEnd = reinterpret_cast<const char*>(&tMessage) + sizeof(tMessage);
            reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &range);
        }
        Node_1403B3AA0* pFound = FindNode(pGame, 10);
        if (!pFound->bActive)
        {
            pUnit->pTargetUnit = pUnit;
            pUnit->nMode = 0x38;
            sub_0000000140262540(pUnit);
            pUnit->nFlags |= 0x400;
        }
    }
    return 0;
}
