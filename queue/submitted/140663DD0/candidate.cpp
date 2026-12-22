struct EngineAllocatorVtbl_140663DD0
{
    void* pfnSlot0;
    void* (*pfnAlloc)(struct EngineAllocator_140663DD0* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct EngineAllocator_140663DD0
{
    EngineAllocatorVtbl_140663DD0* pVtbl;
};
EngineAllocator_140663DD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs legacy source spelling; returns the engine allocator

struct ListNode_1405EABA0
{
    ListNode_1405EABA0* pNext;   // 0x00
    ListNode_1405EABA0* pPrev;   // 0x08
};

struct List_1405EABA0
{
    ListNode_1405EABA0 head;   // 0x00
    unsigned long long nCount;   // 0x10
};
extern List_1405EABA0 g_0000000141A03E68;   // 0x0000000141A03E68

struct Registry_140A15F10;
extern Registry_140A15F10 g_0000000141D0C9E8;   // 0x0000000141D0C9E8
// iblis: differs the listener registry that 0x140A15F10 works on; the other units only take its address as bytes
void sub_0000000140A15F10(Registry_140A15F10* pRegistry, int nKind, void* pResource);   // 0x0000000140A15F10

struct Resource_140663DD0
{
    char pad00[0xB8];
    unsigned int nRefs;                     // 0xB8
    char padBC[0xE8 - 0xBC];
    void* pHandle;                          // 0xE8
    char padF0[0xF8 - 0xF0];
    bool bRegistered;                       // 0xF8
};

struct Array_1405EB170;
void sub_00000001405EB170(void* pUnused, Array_1405EB170* pEntry);   // 0x00000001405EB170
void sub_00000001405E89F0(int nArg);   // 0x00000001405E89F0
void sub_00000001405EA580(void* pObject);   // 0x00000001405EA580
// iblis: differs releases an owner handle of unknown type here

// A pending release: the resource whose last reference went away.
struct PendingNode_140663DD0
{
    ListNode_1405EABA0 tLink;               // 0x00
    Resource_140663DD0* pResource;          // 0x10
};

struct Ref_140663DD0
{
    Resource_140663DD0* pResource;          // 0x00
    void* pOwner;                           // 0x08
};

// Drops the reference: a registered resource is unregistered and released at once; otherwise it gives up one reference,
// and the last one queues it on the pending list. Then releases the owner and clears the reference.
// 0x0000000140663DD0
void sub_0000000140663DD0(Ref_140663DD0* pThis)
{
    Resource_140663DD0* pResource = pThis->pResource;
    if (pResource)
    {
        if (pResource->bRegistered)
        {
            sub_0000000140A15F10(&g_0000000141D0C9E8, 11, pResource->pHandle);
            sub_00000001405EB170(nullptr, reinterpret_cast<Array_1405EB170*>(pResource));
        }
        else if (pResource->nRefs != 0)
        {
            if (--pResource->nRefs == 0)
            {
                EngineAllocator_140663DD0* pAllocator = sub_0000000140BB4BD0();
                auto pfnAlloc = pAllocator->pVtbl->pfnAlloc;
                PendingNode_140663DD0* pNode = (PendingNode_140663DD0*)pfnAlloc(pAllocator, 0x18, 0x10);
                pNode->pResource = pResource;
                pNode->tLink.pNext = g_0000000141A03E68.head.pNext;
                pNode->tLink.pPrev = &g_0000000141A03E68.head;
                g_0000000141A03E68.head.pNext = &pNode->tLink;
                pNode->tLink.pNext->pPrev = &pNode->tLink;
                ++g_0000000141A03E68.nCount;
            }
            sub_00000001405E89F0(0);
        }
    }
    sub_00000001405EA580(pThis->pOwner);
    pThis->pResource = nullptr;
    pThis->pOwner = nullptr;
}
