struct EngineAllocatorVtbl_1405F4490
{
    void* pfnSlot0;
    void* (*pfnAlloc)(struct EngineAllocator_1405F4490* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct EngineAllocator_1405F4490
{
    EngineAllocatorVtbl_1405F4490* pVtbl;
};
EngineAllocator_1405F4490* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs legacy source spelling; returns the engine allocator

struct ListNode_14057C000
{
    ListNode_14057C000* pNext;   // 0x00
    ListNode_14057C000* pPrev;   // 0x08
};

struct List_14057C000
{
    ListNode_14057C000 head;   // 0x00
    unsigned long long nCount;   // 0x10
};
extern List_14057C000 g_0000000141915818;   // 0x0000000141915818

struct Registry_1409A3300;
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
void sub_00000001409A3300(Registry_1409A3300* pRegistry, int nKind, void* pResource);   // 0x00000001409A3300

struct Resource_1405F4490
{
    char pad00[0xB8];
    unsigned int nRefs;                     // 0xB8
    char padBC[0xE8 - 0xBC];
    void* pHandle;                          // 0xE8
    char padF0[0xF8 - 0xF0];
    bool bRegistered;                       // 0xF8
};

struct Array_14057C5D0;
void sub_000000014057C5D0(void* pUnused, Array_14057C5D0* pEntry);   // 0x000000014057C5D0
void sub_0000000140579E40(bool bAll);   // 0x0000000140579E40
void AddItemUnlessNull(void* pItem);   // 0x000000014057B9E0

// A pending release: the resource whose last reference went away.
struct PendingNode_1405F4490
{
    ListNode_14057C000 tLink;               // 0x00
    Resource_1405F4490* pResource;          // 0x10
};

struct Ref_1405F4490
{
    Resource_1405F4490* pResource;          // 0x00
    void* pOwner;                           // 0x08
};

// Drops the reference: a registered resource is unregistered and released at once; otherwise it gives up one reference,
// and the last one queues it on the pending list. Then releases the owner and clears the reference.
// 0x00000001405F4490
void sub_00000001405F4490(void* pMember)
{
    Ref_1405F4490* pThis = (Ref_1405F4490*)pMember;
    Resource_1405F4490* pResource = pThis->pResource;
    if (pResource)
    {
        if (pResource->bRegistered)
        {
            sub_00000001409A3300(&g_0000000141C1D818, 11, pResource->pHandle);
            sub_000000014057C5D0(nullptr, reinterpret_cast<Array_14057C5D0*>(pResource));
        }
        else if (pResource->nRefs != 0)
        {
            if (--pResource->nRefs == 0)
            {
                EngineAllocator_1405F4490* pAllocator = sub_0000000140B3AC60();
                auto pfnAlloc = pAllocator->pVtbl->pfnAlloc;
                PendingNode_1405F4490* pNode = (PendingNode_1405F4490*)pfnAlloc(pAllocator, 0x18, 0x10);
                pNode->pResource = pResource;
                pNode->tLink.pNext = g_0000000141915818.head.pNext;
                pNode->tLink.pPrev = &g_0000000141915818.head;
                g_0000000141915818.head.pNext = &pNode->tLink;
                pNode->tLink.pNext->pPrev = &pNode->tLink;
                ++g_0000000141915818.nCount;
            }
            sub_0000000140579E40(0);
        }
    }
    AddItemUnlessNull(pThis->pOwner);
    pThis->pResource = nullptr;
    pThis->pOwner = nullptr;
}
