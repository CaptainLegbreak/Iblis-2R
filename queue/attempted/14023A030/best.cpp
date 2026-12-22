#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void* Reallocate(void* pMemory, unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct DefaultAllocator_140BB4BD0 : IAllocator_415AEB00
{
    void Slot0() override;                  // 0x000000014064AC10
    void* Alloc(unsigned long long nSize, unsigned long long nAlignment) override;   // 0x0000000140BB4A70
    void* Reallocate(void* pMemory, unsigned long long nSize, unsigned long long nAlignment) override;   // 0x0000000140BB4AB0
    void Slot3() override;                  // 0x0000000140BB4B20
    void Free(void* pMemory) override;      // 0x0000000140BB4B60
    virtual void Slot5();                   // 0x0000000140BB4BA0
};

extern DefaultAllocator_140BB4BD0 g_0000000142093230;   // 0x0000000142093230
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The same accessor where it is inlined: the default allocator, built on first use.

__forceinline IAllocator_415AEB00* Allocator_14023A030()
{
    static IAllocator_415AEB00* s_pAllocator = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
    return s_pAllocator;
}

// The allocator's slots as plain function pointers: allocate and reallocate load theirs into a local first.
struct AllocatorSlots_14023A030
{
    void* pSlot0;
    void* (*pfnAlloc)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void* (*pfnReallocate)(IAllocator_415AEB00* pAllocator, void* pMemory, unsigned long long nSize, unsigned long long nAlignment);
};
__forceinline void* AllocateFrom(IAllocator_415AEB00* pAllocator, unsigned long long nSize)
{
    auto pfnAlloc = (*(AllocatorSlots_14023A030**)pAllocator)->pfnAlloc;
    return pfnAlloc(pAllocator, nSize, 16);
}
__forceinline void* ReallocateFrom(IAllocator_415AEB00* pAllocator, void* pMemory, unsigned long long nSize)
{
    auto pfnReallocate = (*(AllocatorSlots_14023A030**)pAllocator)->pfnReallocate;
    return pfnReallocate(pAllocator, pMemory, nSize, 16);
}

struct ListNode;
void sub_000000014023A3B0(ListNode* pNode);   // 0x000000014023A3B0

// A link of an intrusive list: the previous link is tagged with bit 0 when it is the list's own.
struct Link_14023A030
{
    Link_14023A030* pNext;                  // 0x00
    void* pPrevious;                        // 0x08

    __forceinline Link_14023A030() : pNext(nullptr), pPrevious(nullptr) {}
    __forceinline Link_14023A030* Previous()
    {
        if (((__int64)pPrevious & 1) || !pPrevious)
            return (Link_14023A030*)((__int64)pPrevious & ~(__int64)1);
        int nOffset = (int)(__int64)this - (int)(__int64)pNext->pPrevious;
        return (Link_14023A030*)((char*)pPrevious + nOffset);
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
    __forceinline ~Link_14023A030() { Unlink(); }
};

struct List_14023A030
{
    int nLinkOffset;                        // 0x00
    Link_14023A030 tLink;                   // 0x08

    __forceinline void Terminate()
    {
        tLink.pNext = &tLink;
        tLink.pPrevious = (void*)((unsigned long long)&tLink | 1);
    }
    __forceinline List_14023A030(const List_14023A030& tOther)
    {
        nLinkOffset = tOther.nLinkOffset;
        Terminate();
    }
    __forceinline ~List_14023A030() { sub_000000014023A3B0(reinterpret_cast<ListNode*>(this)); }
};

struct ListArray_14023A030
{
    unsigned int nCount;                    // 0x00
    List_14023A030* pData;                  // 0x08
    unsigned int nCapacity;                 // 0x10

    void Reallocate(unsigned int nNew);
};

// Resizes the storage to nNew lists: destroys the dropped ones, then reallocates in place or moves them to new memory.
// 0x000000014023A030
void ListArray_14023A030::Reallocate(unsigned int nNew)
{
    if (nNew == nCount)
        return;
    List_14023A030* pOld = pData;
    for (unsigned int i = nNew; i < nCount; ++i)
        pOld[i].~List_14023A030();
    nCapacity = nNew;
    pData = (List_14023A030*)ReallocateFrom(Allocator_14023A030(), pOld, (unsigned long long)nNew * sizeof(List_14023A030));
    if (!pData)
    {
        pData = (List_14023A030*)AllocateFrom(sub_0000000140BB4BD0(), (unsigned long long)nNew * sizeof(List_14023A030));
        if (pOld)
        {
            unsigned int nMove = nNew < nCount ? nNew : nCount;
            for (unsigned int i = 0; i < nMove; ++i)
            {
                new (&pData[i]) List_14023A030(pOld[i]);
                pOld[i].~List_14023A030();
            }
            Allocator_14023A030()->Free(pOld);
        }
    }
}
