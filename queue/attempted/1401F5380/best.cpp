#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void* Reallocate(void* pMemory, unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct DefaultAllocator_140B3AC60 : IAllocator_415AEB00
{
    void Slot0() override;                  // 0x00000001405DB460
    void* Alloc(unsigned long long nSize, unsigned long long nAlignment) override;   // 0x0000000140B3AB00
    void* Reallocate(void* pMemory, unsigned long long nSize, unsigned long long nAlignment) override;   // 0x0000000140B3AB40
    void Slot3() override;                  // 0x0000000140B3ABB0
    void Free(void* pMemory) override;      // 0x0000000140B3ABF0
    virtual void Slot5();                   // 0x0000000140B3AC30
};

extern DefaultAllocator_140B3AC60 g_0000000141FA3C18;   // 0x0000000141FA3C18
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The same accessor where it is inlined: the default allocator, built on first use.

__forceinline IAllocator_415AEB00* Allocator_1401F5380()
{
    static IAllocator_415AEB00* s_pAllocator = new (&g_0000000141FA3C18) DefaultAllocator_140B3AC60();
    return s_pAllocator;
}

// The allocator's slots as plain function pointers: allocate and reallocate load theirs into a local first.
struct AllocatorSlots_1401F5380
{
    void* pSlot0;
    void* (*pfnAlloc)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void* (*pfnReallocate)(IAllocator_415AEB00* pAllocator, void* pMemory, unsigned long long nSize, unsigned long long nAlignment);
};
__forceinline void* AllocateFrom(IAllocator_415AEB00* pAllocator, unsigned long long nSize)
{
    auto pfnAlloc = (*(AllocatorSlots_1401F5380**)pAllocator)->pfnAlloc;
    return pfnAlloc(pAllocator, nSize, 16);
}
__forceinline void* ReallocateFrom(IAllocator_415AEB00* pAllocator, void* pMemory, unsigned long long nSize)
{
    auto pfnReallocate = (*(AllocatorSlots_1401F5380**)pAllocator)->pfnReallocate;
    return pfnReallocate(pAllocator, pMemory, nSize, 16);
}

struct ListNode;
void sub_00000001401F5700(ListNode* pNode);   // 0x00000001401F5700

// A link of an intrusive list: the previous link is tagged with bit 0 when it is the list's own.
struct Link_1401F5380
{
    Link_1401F5380* pNext;                  // 0x00
    void* pPrevious;                        // 0x08

    __forceinline Link_1401F5380() : pNext(nullptr), pPrevious(nullptr) {}
    __forceinline Link_1401F5380* Previous()
    {
        if (((__int64)pPrevious & 1) || !pPrevious)
            return (Link_1401F5380*)((__int64)pPrevious & ~(__int64)1);
        int nOffset = (int)(__int64)this - (int)(__int64)pNext->pPrevious;
        return (Link_1401F5380*)((char*)pPrevious + nOffset);
    }
    __forceinline void Unlink()
    {
        if (pNext)
        {
            Previous()->pNext = pNext;
            pNext->pPrevious = pPrevious;
            pNext = nullptr;
            pPrevious = nullptr;
        }
    }
    __forceinline ~Link_1401F5380() { Unlink(); }
};

struct List_1401F5380
{
    int nLinkOffset;                        // 0x00
    Link_1401F5380 tLink;                   // 0x08

    __forceinline void Terminate()
    {
        tLink.pNext = &tLink;
        tLink.pPrevious = (void*)((unsigned long long)&tLink | 1);
    }
    __forceinline List_1401F5380(const List_1401F5380& tOther)
    {
        nLinkOffset = tOther.nLinkOffset;
        Terminate();
    }
    __forceinline ~List_1401F5380() { sub_00000001401F5700(reinterpret_cast<ListNode*>(this)); }
};

struct ListArray_1401F5380
{
    unsigned int nCount;                    // 0x00
    List_1401F5380* pData;                  // 0x08
    unsigned int nCapacity;                 // 0x10

    void Reallocate(unsigned int nNew);
};

// Resizes the storage to nNew lists: destroys the dropped ones, then reallocates in place or moves them to new memory.
// 0x00000001401F5380
void ListArray_1401F5380::Reallocate(unsigned int nNew)
{
    if (nNew == nCount)
        return;
    List_1401F5380* pOld = pData;
    for (unsigned int i = nNew; i < nCount; ++i)
        pOld[i].~List_1401F5380();
    nCapacity = nNew;
    pData = (List_1401F5380*)ReallocateFrom(Allocator_1401F5380(), pOld, (unsigned long long)nNew * sizeof(List_1401F5380));
    if (!pData)
    {
        pData = (List_1401F5380*)AllocateFrom(sub_0000000140B3AC60(), (unsigned long long)nNew * sizeof(List_1401F5380));
        if (pOld)
        {
            unsigned int nMove = nNew < nCount ? nNew : nCount;
            for (unsigned int i = 0; i < nMove; ++i)
            {
                new (&pData[i]) List_1401F5380(pOld[i]);
                pOld[i].~List_1401F5380();
            }
            Allocator_1401F5380()->Free(pOld);
        }
    }
}
