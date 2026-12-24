struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_14088E0C0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer_14088E0C0(Buffer_14088E0C0& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Element_14088E0C0
{
    char _unk0x00[0x48];
    Buffer_14088E0C0 tBuffer;   // 0x48
    char _unk0x60[0x60];
};

// Destroys a range of elements.
// 0x000000014088E0C0
void sub_000000014088E0C0(Element_14088E0C0* pFirst, Element_14088E0C0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        FreeBuffer_14088E0C0(pFirst->tBuffer);
}
