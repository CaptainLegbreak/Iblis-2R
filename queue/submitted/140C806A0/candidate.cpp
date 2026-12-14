struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void ReleaseBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        buffer.pData = nullptr;
    }
}

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Element_0000000140C806A0
{
    Buffer tFirst;                    // 0x00
    char unk0x18[0x58 - 0x18];
    Buffer tSecond;                   // 0x58
    char unk0x70[0x470 - 0x70];
};

// Frees the buffers of every element in [pFirst, pLast).
// 0x0000000140C806A0
void sub_0000000140C806A0(Element_0000000140C806A0* pFirst, Element_0000000140C806A0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        FreeBuffer(pFirst->tSecond);
        FreeBuffer(pFirst->tFirst);
    }
}
