struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140834E10
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer_140834E10(Buffer_140834E10& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Element_140834E10
{
    char _unk0x00[0x8];
    Buffer_140834E10 tBuffer;   // 0x08
    char _unk0x20[0xA0];
};

// Destroys a range of elements.
// 0x0000000140834E10
void sub_0000000140834E10(Element_140834E10* pFirst, Element_140834E10* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        FreeBuffer_140834E10(pFirst->tBuffer);
}
