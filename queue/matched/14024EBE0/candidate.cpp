struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_14024EBE0
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
};

struct Owner_14024EBE0
{
    Array_14024EBE0 first;                  // 0x00
    char unk0x18[0x30 - 0x18];
    Array_14024EBE0 second;                 // 0x30
};

// Frees both owned buffers (the second one first) and clears their pointers.
// 0x000000014024EBE0
void sub_000000014024EBE0(Owner_14024EBE0* pThis)
{
    if (pThis->second.nCapacity >= 0)
    {
        void* pData = pThis->second.pData;
        sub_0000000140BB4BD0()->Free(pData);
        pThis->second.pData = nullptr;
    }
    if (pThis->first.nCapacity >= 0)
    {
        void* pData = pThis->first.pData;
        sub_0000000140BB4BD0()->Free(pData);
        pThis->first.pData = nullptr;
    }
}
