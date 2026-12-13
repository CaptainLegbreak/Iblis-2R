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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_14024ED70
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
struct Element_14024ED70
{
    char aUnk00[0x38];
    Buffer_14024ED70 tBuffer;                   // 0x38
};

// 0x000000014024ED70
void sub_000000014024ED70(Element_14024ED70* pFirst, Element_14024ED70* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Buffer_14024ED70& tBuffer = pFirst->tBuffer;
        if (tBuffer.nCapacity >= 0)
        {
            void* pMemory = tBuffer.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            tBuffer.pData = nullptr;
        }
    }
}
