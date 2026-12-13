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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1408BF960
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
struct Element_1408BF960
{
    char aUnk00[0x28];
    Buffer_1408BF960 tBuffer;                   // 0x28
    char aUnk40[0x8];
};

// 0x00000001408BF960
void sub_00000001408BF960(Element_1408BF960* pFirst, Element_1408BF960* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Buffer_1408BF960& tBuffer = pFirst->tBuffer;
        if (tBuffer.nCapacity >= 0)
        {
            void* pMemory = tBuffer.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            tBuffer.pData = nullptr;
        }
    }
}
