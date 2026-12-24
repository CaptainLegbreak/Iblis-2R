// Destroys a range of 0x48-byte elements: frees each one's buffer at +0x28 when it owns its storage and clears its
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

struct Buffer_14084E460
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
struct Element_14084E460
{
    char aUnk00[0x28];
    Buffer_14084E460 tBuffer;                   // 0x28
    char aUnk40[0x8];
};

// 0x000000014084E460
void sub_000000014084E460(Element_14084E460* pFirst, Element_14084E460* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Buffer_14084E460& tBuffer = pFirst->tBuffer;
        if (tBuffer.nCapacity >= 0)
        {
            void* pMemory = tBuffer.pData;
            sub_0000000140B3AC60()->Free(pMemory);
            tBuffer.pData = nullptr;
        }
    }
}
