struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Allocator_14032F5E0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);              // 0x20
};

struct Inner_14032F5E0
{
    void* p00;                              // 0x00
    void* pBuffer;                          // 0x08
};

struct Record_14032F5E0
{
    char aUnk00[0x28];
    Inner_14032F5E0* pInner;                // 0x28
};

inline void Free_14032F5E0(void* pMemory)
{
    sub_000000014075F1C0();
    reinterpret_cast<Allocator_14032F5E0*>((char*)&allocator)->Free(pMemory);
}

// Frees a record through the global allocator, together with its inner block and that block's buffer.
// 0x000000014032F5E0
void sub_000000014032F5E0(void* pOwner, Record_14032F5E0* pRecord)
{
    Inner_14032F5E0* pInner = pRecord->pInner;
    if (pInner)
    {
        sub_000000014075F1C0();
        if (pInner->pBuffer)
            reinterpret_cast<Allocator_14032F5E0*>((char*)&allocator)->Free(pInner->pBuffer);
        Free_14032F5E0(pInner);
    }
    Free_14032F5E0(pRecord);
}
