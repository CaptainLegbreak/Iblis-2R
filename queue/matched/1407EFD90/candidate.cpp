extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

static __forceinline void Release_1407EFD90(Shared_0000000140614050* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

struct Node_1407EFD90 : Shared_0000000140614050
{
    SharedRef_0000000140614050 tParent;     // 0x10
    SharedRef_0000000140614050 tLink;       // 0x18
};

// A reference-holding parameter, released by the callee.
struct NodeRef_1407EFD90
{
    Node_1407EFD90* pNode;
    NodeRef_1407EFD90(const NodeRef_1407EFD90& other);
    ~NodeRef_1407EFD90() { Release_1407EFD90(pNode); }
};

void sub_00000001407EF8F0(Node_1407EFD90* pNode);   // 0x00000001407EF8F0

// Detaches the node, then links it under the given parent: takes the parent's link, points the link back at
// the node, and makes the parent hold the node.
// 0x00000001407EFD90
void sub_00000001407EFD90(Node_1407EFD90* pNode, NodeRef_1407EFD90 tParent)
{
    sub_00000001407EF8F0(pNode);
    if (!tParent.pNode)
        return;
    sub_000000014061D0E0(&pNode->tLink, tParent.pNode->tLink.pShared);
    if (pNode->tLink.pShared)
        sub_000000014061D0E0(&((Node_1407EFD90*)pNode->tLink.pShared)->tParent, pNode);

    Shared_0000000140614050* pNew = tParent.pNode;
    Shared_0000000140614050* pOld = pNode->tParent.pShared;
    if (pNew != pOld)
    {
        if (pNew)
        {
            _InterlockedIncrement(&pNew->nRefs);
            pOld = pNode->tParent.pShared;
        }
        pNode->tParent.pShared = pNew;
        Release_1407EFD90(pOld);
    }
    sub_000000014061D0E0(&((Node_1407EFD90*)pNode->tParent.pShared)->tLink, pNode);
}
