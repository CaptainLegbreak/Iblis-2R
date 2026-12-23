// Not original: the _ReadWriteBarrier() call makes no instructions; it keeps the count read before the stores that follow.
// Tells the quests that a player activated an NPC, collects the messages they add and sends them to the player's client
// (packet 0x27), then sends the quests' current flags. QUESTS_NPCActivateSpeeches of 1.14d.
#include "D2Assert.h"
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100

struct IAllocator_1402E08A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

// The messages the quests add, as a list.
struct Node_1402E08A0
{
    unsigned short nMessage;                // 0x00
    unsigned short unk0x02;
    unsigned char nMenu;                    // 0x04
    char unk0x05[0x03];
    Node_1402E08A0* pNext;                  // 0x08
};
struct List_1402E08A0
{
    short nCount;                           // 0x00
    char unk0x02[0x06];
    Node_1402E08A0* pHead;                  // 0x08
};
void sub_00000001402E08A0(List_1402E08A0* pList);   // 0x00000001402E08A0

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
    int nId;                                // 0x000
};
struct PlayerData_14036B620
{
    char unk0x00[0xF0];
    Target_14035EB80* pClient;              // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    int id;                                 // 0x08
    char unk0x0C[0x04];
    PlayerData_14036B620* pPlayerData;      // 0x10
};
struct Game;
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
void sub_00000001403667B0(D2UnitStrc* pUnit, D2UnitStrc* pPlayer, D2UnitStrc* pTarget, void* pExtra);   // 0x00000001403667B0
void sub_0000000140368380(Game* pGame, Target_14035EB80* pClient);   // 0x0000000140368380

#pragma pack(push, 1)
struct Message_14036B620
{
    unsigned char nMenu;                    // 0x00
    unsigned char unk0x01;
    unsigned short nMessage;                // 0x02
};
struct MessageList_14036B620
{
    unsigned char nCount;                   // 0x00
    unsigned char unk0x01;
    Message_14036B620 aMessages[8];         // 0x02
};
struct Packet_14036B620
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitGUID;                          // 0x02
    MessageList_14036B620 tMessages;        // 0x06
};
#pragma pack(pop)

inline Target_14035EB80* GetClient(D2UnitStrc* pPlayer)
{
    return pPlayer && pPlayer->dwUnitType == 0 ? pPlayer->pPlayerData->pClient : nullptr;
}
inline int GetUnitGUID(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->id : -1;
}
inline int GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}
inline List_1402E08A0* AllocateList()
{
    sub_00000001407D0100();
    List_1402E08A0* pList = (List_1402E08A0*)reinterpret_cast<IAllocator_1402E08A0*>((char*)&allocator)->Allocate(sizeof(List_1402E08A0), 0x10);
    *pList = {};
    return pList;
}
inline void FreeList(List_1402E08A0* pList)
{
    sub_00000001402E08A0(pList);
    sub_00000001407D0100();
    reinterpret_cast<IAllocator_1402E08A0*>((char*)&allocator)->Free(pList);
}
inline void CreateMessageList(const List_1402E08A0* pList, const unsigned char nCount, MessageList_14036B620* pMessages)
{
    memset(pMessages, 0, sizeof(*pMessages));
    long long i = 0;
    Node_1402E08A0* pNode = pList->pHead;
    pMessages->nCount = nCount;
    for (; pNode; pNode = pNode->pNext)
    {
        D2_ASSERT(i < 8);
        pMessages->aMessages[i].nMenu = pNode->nMenu;
        pMessages->aMessages[i].nMessage = pNode->nMessage;
        ++i;
    }
}
inline void SendPacket0x27(Target_14035EB80* pClient, const Packet_14036B620& tFrom)
{
    Packet_14036B620 tPacket = tFrom;
    if (pClient)
    {
        sub_000000014035FA10(pClient);
        StringRange_14035EB80 range = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nId, &range);
    }
}

// 0x000000014036B620
void sub_000000014036B620(Game* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget)
{
    List_1402E08A0* pMessages = AllocateList();
    Target_14035EB80* pClient = GetClient(pPlayer);
    sub_00000001403667B0((D2UnitStrc*)pClient, pPlayer, pTarget, (void*)pMessages);
    Packet_14036B620 tPacket;
    tPacket.nHeader = 0x27;
    int nType;
    if (!pTarget)
    {
        tPacket.nUnitGUID = -1;
        nType = 6;
    }
    else
    {
        tPacket.nUnitGUID = pTarget->id;
        nType = pTarget->dwUnitType;
    }
    _ReadWriteBarrier();
    tPacket.nUnitType = nType;
    const unsigned char nCount = (unsigned char)pMessages->nCount;
    CreateMessageList(pMessages, nCount, &tPacket.tMessages);
    SendPacket0x27(pClient, tPacket);
    FreeList(pMessages);
    sub_0000000140368380(pGame, pClient);
}
