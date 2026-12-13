struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1408FF660
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer_1408FF660(Buffer_1408FF660& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Element_1408FF660
{
    char _unk0x00[0x48];
    Buffer_1408FF660 tBuffer;   // 0x48
    char _unk0x60[0x60];
};

// Destroys a range of elements.
// 0x00000001408FF660
void sub_00000001408FF660(Element_1408FF660* pFirst, Element_1408FF660* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        FreeBuffer_1408FF660(pFirst->tBuffer);
}
