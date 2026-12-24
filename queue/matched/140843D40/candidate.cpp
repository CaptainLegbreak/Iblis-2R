// Destroys a range of 0x20-byte elements: frees each one's buffer at +0x8 when it owns its storage and clears its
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

struct Buffer_140843D40
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
struct Element_140843D40
{
    char aUnk00[0x8];
    Buffer_140843D40 tBuffer;                   // 0x8
};

// 0x0000000140843D40
void sub_0000000140843D40(Element_140843D40* pFirst, Element_140843D40* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Buffer_140843D40& tBuffer = pFirst->tBuffer;
        if (tBuffer.nCapacity >= 0)
        {
            void* pMemory = tBuffer.pData;
            sub_0000000140B3AC60()->Free(pMemory);
            tBuffer.pData = nullptr;
        }
    }
}
