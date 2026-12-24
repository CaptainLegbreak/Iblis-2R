extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

static __forceinline void Release_14077EC70(Shared_00000001405A5060* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

struct Node_7EF8F0 : Shared_00000001405A5060
{
    SharedRef_00000001405A5060 tParent;     // 0x10
    SharedRef_00000001405A5060 tLink;       // 0x18
};

// A reference-holding parameter, released by the callee.
struct NodeRef_14077EC70
{
    Node_7EF8F0* pNode;
    NodeRef_14077EC70(const NodeRef_14077EC70& other);
    ~NodeRef_14077EC70() { Release_14077EC70(pNode); }
};

void sub_000000014077E7D0(Node_7EF8F0* p);   // 0x000000014077E7D0

// Detaches the node, then links it under the given parent: takes the parent's link, points the link back at
// the node, and makes the parent hold the node.
// 0x000000014077EC70
void sub_000000014077EC70(Node_7EF8F0* pNode, NodeRef_14077EC70 tParent)
{
    sub_000000014077E7D0(pNode);
    if (!tParent.pNode)
        return;
    sub_00000001405AD780(&pNode->tLink, tParent.pNode->tLink.pShared);
    if (pNode->tLink.pShared)
        sub_00000001405AD780(&((Node_7EF8F0*)pNode->tLink.pShared)->tParent, pNode);

    Shared_00000001405A5060* pNew = tParent.pNode;
    Shared_00000001405A5060* pOld = pNode->tParent.pShared;
    if (pNew != pOld)
    {
        if (pNew)
        {
            _InterlockedIncrement(&pNew->nRefs);
            pOld = pNode->tParent.pShared;
        }
        pNode->tParent.pShared = pNew;
        Release_14077EC70(pOld);
    }
    sub_00000001405AD780(&((Node_7EF8F0*)pNode->tParent.pShared)->tLink, pNode);
}
