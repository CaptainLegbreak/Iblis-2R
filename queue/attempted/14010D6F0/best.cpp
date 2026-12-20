#include "D2Assert.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_14064B310
{
    void* pKey;                                 // 0x00
    Node_14064B310* pNext;                      // 0x08
};

struct List_14064B310
{
    Node_14064B310* pHead;                      // 0x00
};
void sub_000000014064B310(List_14064B310* pList, void* pKey);   // 0x000000014064B310

struct Link_14010D650;
#pragma pack(push, 1)
struct Unit_14010D650
{
    char pad00[0x34];
    Link_14010D650* pLink;   // 0x34
    int nState;              // 0x3C
    char pad40[0x12];
    int n52;                 // 0x52
};
#pragma pack(pop)
void sub_000000014010D650(Unit_14010D650* pUnit);   // 0x000000014010D650

struct Member_14010D6F0
{
    char unk00[0xC0];
    List_14064B310 tWatchers;                   // 0xC0
};

#pragma pack(push, 1)
struct Group_14010D6F0
{
    int nActive;                                // 0x00
    char unk04[0x08];
    void* pKey;                                 // 0x0C
    char unk14[0x18];
    List_14064B310 tMembers;                    // 0x2C
};
#pragma pack(pop)

extern Group_14010D6F0** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8

inline Group_14010D6F0** Find_14010D6F0(Group_14010D6F0** ppFirst, Group_14010D6F0** ppLast, Group_14010D6F0* pGroup)
{
    for (; ppFirst != ppLast; ++ppFirst)
    {
        if (*ppFirst == pGroup)
            return ppFirst;
    }
    return ppLast;
}

inline void RemoveNode_14010D6F0(List_14064B310* pList, void* pKey)
{
    Node_14064B310* pHead = pList->pHead;
    Node_14064B310* pPrev = nullptr;
    for (Node_14064B310* pNode = pHead; pNode; pNode = pNode->pNext)
    {
        Node_14064B310* pCurrent = pNode;
        D2_ASSERT(pCurrent != nullptr);
        if (pCurrent->pKey == pKey)
        {
            if (pHead == pNode)
                pList->pHead = pNode->pNext;
            if (pPrev)
                pPrev->pNext = pNode->pNext;
            sub_0000000140BB4BD0()->Free(pNode);
            return;
        }
        pPrev = pNode;
    }
}

// Removes a group from the global group list, drops it from each member's watcher list, frees its member
// nodes, detaches it and marks it inactive.
// 0x000000014010D6F0
void sub_000000014010D6F0(Group_14010D6F0* pGroup)
{
    if (!pGroup)
        return;

    Group_14010D6F0** ppFirst = g_0000000141E122A0;
    Group_14010D6F0** ppLast = ppFirst + g_0000000141E122A8;
    Group_14010D6F0** ppIt = Find_14010D6F0(ppFirst, ppLast, pGroup);
    if (ppIt != ppLast)
    {
        --ppLast;
        if (ppIt != ppLast)
            *ppIt = *ppLast;
        --g_0000000141E122A8;
    }

    for (Node_14064B310* pNode = pGroup->tMembers.pHead; pNode; pNode = pNode->pNext)
    {
        Member_14010D6F0* pMember = (Member_14010D6F0*)pNode->pKey;
        D2_ASSERT(pMember);
        sub_000000014064B310(&pMember->tWatchers, pGroup->pKey);
    }

    while (pGroup->tMembers.pHead)
        RemoveNode_14010D6F0(&pGroup->tMembers, pGroup->tMembers.pHead->pKey);

    sub_000000014010D650((Unit_14010D650*)pGroup);
    pGroup->nActive = 0;
}
