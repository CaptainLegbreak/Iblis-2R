// 0x000000014110BBC0  frees every node of a chained hash map (each holds a generated message and a ref-counted
// object), then the bucket array.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owned_0000000140C18100
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// A generated message: vtable, metadata and has-bits, and an owned submessage.
struct Message_0000000140C18100
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned_0000000140C18100* pOwned;         // 0x18
};
extern Message_0000000140C18100* g_0000000141E0F9B8;   // 0x0000000141E0F9B8
// iblis: differs the default instance of this message, compared with the object being destroyed
extern const char g_00000001417CE390[];   // 0x00000001417CE390
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Shared_14110BBC0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    long nRefs;                             // 0x08
};

struct Node_14110BBC0
{
    Node_14110BBC0* pNext;                  // 0x00
    Message_0000000140C18100 tMessage;      // 0x08
    char aGap28[8];                         // 0x28
    Shared_14110BBC0* pShared;              // 0x30
};

struct Map_14110BBC0
{
    unsigned long long nBuckets;            // 0x00
    Node_14110BBC0** ppBuckets;             // 0x08
};

// 0x000000014110BBC0
void sub_000000014110BBC0(Map_14110BBC0* pMap)
{
    Node_14110BBC0** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return;
    for (unsigned long long i = 0; i < pMap->nBuckets; ++i)
    {
        Node_14110BBC0* pNode = pMap->ppBuckets[i];
        while (pNode)
        {
            Node_14110BBC0* pNext = pNode->pNext;
            Message_0000000140C18100* pMessage = &pNode->tMessage;
            Shared_14110BBC0* pShared = pNode->pShared;
            if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
                pShared->DeletingDestructor(1);
            // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
            if (pMessage != g_0000000141E0F9B8)
            {
                pMessage->pVtbl = g_00000001417CE390;
                if (pMessage->pOwned)
                    pMessage->pOwned->DeletingDestructor(1);
            }
            else
                pMessage->pVtbl = g_00000001417CE390;
            sub_0000000140A7CCF0(&pMessage->aMembers[0x0]);
            pMessage->pVtbl = g_000000014176C5F0;
            sub_0000000140BB4BD0()->Free(pNode);
            pNode = pNext;
        }
    }
    sub_0000000140BB4BD0()->Free(pMap->ppBuckets);
    pMap->ppBuckets = 0;
}
