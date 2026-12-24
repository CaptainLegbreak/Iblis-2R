// Not original: the _ReadWriteBarrier() call makes no instructions; it keeps the count read before the stores that follow.
// Tells the quests that a player activated an NPC, collects the messages they add and sends them to the player's client
// (packet 0x27), then sends the quests' current flags. QUESTS_NPCActivateSpeeches of 1.14d.
#include "D2Assert.h"
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

struct IAllocator_140296930
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

// The messages the quests add, as a list.
struct Node_140296930
{
    unsigned short nMessage;                // 0x00
    unsigned short unk0x02;
    unsigned char nMenu;                    // 0x04
    char unk0x05[0x03];
    Node_140296930* pNext;                  // 0x08
};
struct List_140296930
{
    short nCount;                           // 0x00
    char unk0x02[0x06];
    Node_140296930* pHead;                  // 0x08
};
void sub_0000000140296930(List_140296930* pList);   // 0x0000000140296930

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
    int nId;                                // 0x000
};
struct PlayerData_140320230
{
    char unk0x00[0xF0];
    Target_140313930* pClient;              // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    int id;                                 // 0x08
    char unk0x0C[0x04];
    PlayerData_140320230* pPlayerData;      // 0x10
};
struct Game;
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
void sub_000000014031B340(D2UnitStrc* pUnit, D2UnitStrc* pPlayer, D2UnitStrc* pTarget, void* pExtra);   // 0x000000014031B340
void sub_000000014031CF90(Game* pGame, Target_140313930* pClient);   // 0x000000014031CF90

#pragma pack(push, 1)
struct Message_140320230
{
    unsigned char nMenu;                    // 0x00
    unsigned char unk0x01;
    unsigned short nMessage;                // 0x02
};
struct MessageList_140320230
{
    unsigned char nCount;                   // 0x00
    unsigned char unk0x01;
    Message_140320230 aMessages[8];         // 0x02
};
struct Packet_140320230
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitGUID;                          // 0x02
    MessageList_140320230 tMessages;        // 0x06
};
#pragma pack(pop)

inline Target_140313930* GetClient(D2UnitStrc* pPlayer)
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
inline List_140296930* AllocateList()
{
    sub_000000014075F1C0();
    List_140296930* pList = (List_140296930*)reinterpret_cast<IAllocator_140296930*>((char*)&allocator)->Allocate(sizeof(List_140296930), 0x10);
    *pList = {};
    return pList;
}
inline void FreeList(List_140296930* pList)
{
    sub_0000000140296930(pList);
    sub_000000014075F1C0();
    reinterpret_cast<IAllocator_140296930*>((char*)&allocator)->Free(pList);
}
inline void CreateMessageList(const List_140296930* pList, const unsigned char nCount, MessageList_140320230* pMessages)
{
    memset(pMessages, 0, sizeof(*pMessages));
    long long i = 0;
    Node_140296930* pNode = pList->pHead;
    pMessages->nCount = nCount;
    for (; pNode; pNode = pNode->pNext)
    {
        D2_ASSERT(i < 8);
        pMessages->aMessages[i].nMenu = pNode->nMenu;
        pMessages->aMessages[i].nMessage = pNode->nMessage;
        ++i;
    }
}
inline void SendPacket0x27(Target_140313930* pClient, const Packet_140320230& tFrom)
{
    Packet_140320230 tPacket = tFrom;
    if (pClient)
    {
        sub_00000001403147B0(pClient);
        StringRange_140313930 range = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nId, &range);
    }
}

// 0x0000000140320230
void sub_0000000140320230(Game* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget)
{
    List_140296930* pMessages = AllocateList();
    Target_140313930* pClient = GetClient(pPlayer);
    sub_000000014031B340((D2UnitStrc*)pClient, pPlayer, pTarget, (void*)pMessages);
    Packet_140320230 tPacket;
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
    sub_000000014031CF90(pGame, pClient);
}
