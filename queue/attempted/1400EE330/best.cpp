#include "D2Assert.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_1405DBB60
{
    void* pKey;                                 // 0x00
    Node_1405DBB60* pNext;                      // 0x08
};

struct List_1405DBB60
{
    Node_1405DBB60* pHead;                      // 0x00
};
void sub_00000001405DBB60(List_1405DBB60* pList, void* pKey);   // 0x00000001405DBB60

struct Link_1400EE290;
#pragma pack(push, 1)
struct Unit_1400EE290
{
    char pad00[0x34];
    Link_1400EE290* pLink;   // 0x34
    int nState;              // 0x3C
    char pad40[0x12];
    int n52;                 // 0x52
};
#pragma pack(pop)
void sub_00000001400EE290(Unit_1400EE290* pUnit);   // 0x00000001400EE290

struct Member_1400EE330
{
    char unk00[0xC0];
    List_1405DBB60 tWatchers;                   // 0xC0
};

#pragma pack(push, 1)
struct Group_1400EE330
{
    int nActive;                                // 0x00
    char unk04[0x08];
    void* pKey;                                 // 0x0C
    char unk14[0x18];
    List_1405DBB60 tMembers;                    // 0x2C
};
#pragma pack(pop)

extern Group_1400EE330** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068

inline Group_1400EE330** Find_1400EE330(Group_1400EE330** ppFirst, Group_1400EE330** ppLast, Group_1400EE330* pGroup)
{
    for (; ppFirst != ppLast; ++ppFirst)
    {
        if (*ppFirst == pGroup)
            return ppFirst;
    }
    return ppLast;
}

inline void RemoveNode_1400EE330(List_1405DBB60* pList, void* pKey)
{
    Node_1405DBB60* pHead = pList->pHead;
    Node_1405DBB60* pPrev = nullptr;
    for (Node_1405DBB60* pNode = pHead; pNode; pNode = pNode->pNext)
    {
        Node_1405DBB60* pCurrent = pNode;
        D2_ASSERT(pCurrent != nullptr);
        if (pCurrent->pKey == pKey)
        {
            if (pHead == pNode)
                pList->pHead = pNode->pNext;
            if (pPrev)
                pPrev->pNext = pNode->pNext;
            sub_0000000140B3AC60()->Free(pNode);
            return;
        }
        pPrev = pNode;
    }
}

// Removes a group from the global group list, drops it from each member's watcher list, frees its member
// nodes, detaches it and marks it inactive.
// 0x00000001400EE330
void sub_00000001400EE330(Group_1400EE330* pGroup)
{
    if (!pGroup)
        return;

    Group_1400EE330** ppFirst = g_0000000141D23060;
    Group_1400EE330** ppLast = ppFirst + g_0000000141D23068;
    Group_1400EE330** ppIt = Find_1400EE330(ppFirst, ppLast, pGroup);
    if (ppIt != ppLast)
    {
        --ppLast;
        if (ppIt != ppLast)
            *ppIt = *ppLast;
        --g_0000000141D23068;
    }

    for (Node_1405DBB60* pNode = pGroup->tMembers.pHead; pNode; pNode = pNode->pNext)
    {
        Member_1400EE330* pMember = (Member_1400EE330*)pNode->pKey;
        D2_ASSERT(pMember);
        sub_00000001405DBB60(&pMember->tWatchers, pGroup->pKey);
    }

    while (pGroup->tMembers.pHead)
        RemoveNode_1400EE330(&pGroup->tMembers, pGroup->tMembers.pHead->pKey);

    sub_00000001400EE290((Unit_1400EE290*)pGroup);
    pGroup->nActive = 0;
}
