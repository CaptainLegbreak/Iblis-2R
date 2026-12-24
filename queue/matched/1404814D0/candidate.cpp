// Destructor body: frees the three owned buffers, newest first, then releases the tagged slot at +0x18.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0
extern const char g_00000001416499B0[];   // 0x00000001416499B0

struct Buffer_00000001404814D0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer_00000001404814D0& tBuffer)
{
    if (tBuffer.nCapacity >= 0)
    {
        void* pMemory = tBuffer.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Object_00000001404814D0
{
    const void* pVtbl;                          // 0x000
    char _unk0x008[0x10];
    char tSlot[0x38];                           // 0x018
    Buffer_00000001404814D0 tFirst;             // 0x050
    char _unk0x068[0x40];
    Buffer_00000001404814D0 tSecond;            // 0x0A8
    char _unk0x0C0[0x48];
    Buffer_00000001404814D0 tThird;             // 0x108
};

// 0x00000001404814D0
void sub_00000001404814D0(Object_00000001404814D0* pObject)
{
    pObject->pVtbl = g_00000001416499B0;
    FreeBuffer(pObject->tThird);
    FreeBuffer(pObject->tSecond);
    FreeBuffer(pObject->tFirst);
    sub_000000014007E4D0(reinterpret_cast<TaggedSlot14007E4D0*>(pObject->tSlot));
}
