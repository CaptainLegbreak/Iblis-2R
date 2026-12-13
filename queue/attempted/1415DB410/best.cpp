// At exit: frees the global string's heap storage through the default allocator, unless it is inline.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeFn_1415DB410)(IAllocator_415AEB00* pAllocator, void* pMemory);
struct AllocatorVtbl_1415DB410 { void* apSlots[4]; FreeFn_1415DB410 pfnFree; };

struct InlineString16
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10: negative while the text is inline
    char aInline[16];
    ~InlineString16()
    {
        if (nCapacity >= 0)
        {
            char* pHeap = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            FreeFn_1415DB410 pfnFree = (*(AllocatorVtbl_1415DB410**)pAllocator)->pfnFree;
            pfnFree(pAllocator, pHeap);
        }
    }
};

extern InlineString16 g_0000000141D275D8;   // 0x0000000141D275D8

// 0x00000001415DB410
void sub_00000001415DB410()
{
    g_0000000141D275D8.~InlineString16();
}
