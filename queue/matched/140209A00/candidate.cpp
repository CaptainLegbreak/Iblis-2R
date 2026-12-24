// Destroys a range of 0x50-byte elements: frees each one's buffer at +0x38 when it owns its storage and clears its
// data pointer.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140209A00
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
struct Element_140209A00
{
    char aUnk00[0x38];
    Buffer_140209A00 tBuffer;                   // 0x38
};

// 0x0000000140209A00
void sub_0000000140209A00(Element_140209A00* pFirst, Element_140209A00* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Buffer_140209A00& tBuffer = pFirst->tBuffer;
        if (tBuffer.nCapacity >= 0)
        {
            void* pMemory = tBuffer.pData;
            sub_0000000140B3AC60()->Free(pMemory);
            tBuffer.pData = nullptr;
        }
    }
}
