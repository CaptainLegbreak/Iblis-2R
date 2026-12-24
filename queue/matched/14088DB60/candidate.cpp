// Releases a buffer owned by a growable array member when its capacity is not negative, then clears the pointer.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_000000014088DB60_Owner
{
    char unk0x00[0x30];
    void* pData;               // +0x30
    char unk0x38[0x08];
    long long nCapacity;       // +0x40
};

// 0x000000014088DB60
void sub_000000014088DB60(sub_000000014088DB60_Owner* pThis)
{
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140B3AC60()->Free(pData);
        pThis->pData = nullptr;
    }
}
