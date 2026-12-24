// 0x0000000141087800  frees every node of a chained hash map (each holds a generated message and a ref-counted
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
__declspec(noalias) IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owned_0000000140B9D430
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// A generated message: vtable, metadata and has-bits, and an owned submessage.
struct Message
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned_0000000140B9D430* pOwned;         // 0x18
};
extern Message* ChannelId_default_instance_;   // 0x0000000141D207F0
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Shared_141087800
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    long nRefs;                             // 0x08
};

struct Node_141087800
{
    Node_141087800* pNext;                  // 0x00
    Message tMessage;      // 0x08
    char aGap28[8];                         // 0x28
    Shared_141087800* pShared;              // 0x30
};

struct Map_141087800
{
    unsigned long long nBuckets;            // 0x00
    Node_141087800** ppBuckets;             // 0x08
};

// 0x0000000141087800
void sub_0000000141087800(Map_141087800* pMap)
{
    Node_141087800** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return;
    for (unsigned long long i = 0; i < pMap->nBuckets; ++i)
    {
        Node_141087800* pNode = pMap->ppBuckets[i];
        while (pNode)
        {
            Node_141087800* pNext = pNode->pNext;
            Message* pMessage = &pNode->tMessage;
            Shared_141087800* pShared = pNode->pShared;
            if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
                pShared->DeletingDestructor(1);
            // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
            if (pMessage != ChannelId_default_instance_)
            {
                pMessage->pVtbl = (const char*)g_00000001416E0F88;
                if (pMessage->pOwned)
                    pMessage->pOwned->DeletingDestructor(1);
            }
            else
                pMessage->pVtbl = (const char*)g_00000001416E0F88;
            sub_0000000140A02FE0(&pMessage->aMembers[0x0]);
            pMessage->pVtbl = g_000000014167F0C8;
            sub_0000000140B3AC60()->Free(pNode);
            pNode = pNext;
        }
    }
    sub_0000000140B3AC60()->Free(pMap->ppBuckets);
    pMap->ppBuckets = 0;
}
