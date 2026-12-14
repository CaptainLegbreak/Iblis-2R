// Destructor body: frees the three owned buffers, newest first, then releases the tagged slot at +0x18.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct TaggedSlot14008DC40;
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40
extern const char g_0000000141736450[];   // 0x0000000141736450

struct Buffer_00000001404CD880
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer_00000001404CD880& tBuffer)
{
    if (tBuffer.nCapacity >= 0)
    {
        void* pMemory = tBuffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Object_00000001404CD880
{
    const void* pVtbl;                          // 0x000
    char _unk0x008[0x10];
    char tSlot[0x38];                           // 0x018
    Buffer_00000001404CD880 tFirst;             // 0x050
    char _unk0x068[0x40];
    Buffer_00000001404CD880 tSecond;            // 0x0A8
    char _unk0x0C0[0x48];
    Buffer_00000001404CD880 tThird;             // 0x108
};

// 0x00000001404CD880
void sub_00000001404CD880(Object_00000001404CD880* pObject)
{
    pObject->pVtbl = g_0000000141736450;
    FreeBuffer(pObject->tThird);
    FreeBuffer(pObject->tSecond);
    FreeBuffer(pObject->tFirst);
    sub_000000014008DC40(reinterpret_cast<TaggedSlot14008DC40*>(pObject->tSlot));
}
