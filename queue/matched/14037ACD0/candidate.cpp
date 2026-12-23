struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Allocator_14037ACD0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);              // 0x20
};

struct Inner_14037ACD0
{
    void* p00;                              // 0x00
    void* pBuffer;                          // 0x08
};

struct Record_14037ACD0
{
    char aUnk00[0x28];
    Inner_14037ACD0* pInner;                // 0x28
};

inline void Free_14037ACD0(void* pMemory)
{
    sub_00000001407D0100();
    reinterpret_cast<Allocator_14037ACD0*>((char*)&allocator)->Free(pMemory);
}

// Frees a record through the global allocator, together with its inner block and that block's buffer.
// 0x000000014037ACD0
void sub_000000014037ACD0(void* pOwner, Record_14037ACD0* pRecord)
{
    Inner_14037ACD0* pInner = pRecord->pInner;
    if (pInner)
    {
        sub_00000001407D0100();
        if (pInner->pBuffer)
            reinterpret_cast<Allocator_14037ACD0*>((char*)&allocator)->Free(pInner->pBuffer);
        Free_14037ACD0(pInner);
    }
    Free_14037ACD0(pRecord);
}
