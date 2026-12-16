// 0x0000000140087440  releases the two owned buffers of every 0xE0-byte entry in [pBegin, pEnd).

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140087440
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned
};

inline void ReleaseBuffer_140087440(Buffer_140087440& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        buffer.pData = nullptr;
    }
}

struct Entry_140087440
{
    char unk0x00[0x28];
    Buffer_140087440 tFirst;        // 0x28
    char unk0x40[0x90 - 0x40];
    Buffer_140087440 tSecond;       // 0x90
    char unk0xA8[0xE0 - 0xA8];
};

// 0x0000000140087440
void sub_0000000140087440(Entry_140087440* pBegin, Entry_140087440* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        ReleaseBuffer_140087440(pBegin->tSecond);
        ReleaseBuffer_140087440(pBegin->tFirst);
    }
}
