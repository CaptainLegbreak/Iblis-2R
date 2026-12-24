struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_140209870
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
};

struct Owner_140209870
{
    Array_140209870 first;                  // 0x00
    char unk0x18[0x30 - 0x18];
    Array_140209870 second;                 // 0x30
};

// Frees both owned buffers (the second one first) and clears their pointers.
// 0x0000000140209870
void sub_0000000140209870(Owner_140209870* pThis)
{
    if (pThis->second.nCapacity >= 0)
    {
        void* pData = pThis->second.pData;
        sub_0000000140B3AC60()->Free(pData);
        pThis->second.pData = nullptr;
    }
    if (pThis->first.nCapacity >= 0)
    {
        void* pData = pThis->first.pData;
        sub_0000000140B3AC60()->Free(pData);
        pThis->first.pData = nullptr;
    }
}
