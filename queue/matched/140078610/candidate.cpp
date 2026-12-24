// 0x0000000140078610  releases the two owned buffers of every 0xE0-byte entry in [pBegin, pEnd).

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140078610
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned
};

inline void ReleaseBuffer_140078610(Buffer_140078610& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        buffer.pData = nullptr;
    }
}

struct Entry_140078610
{
    char unk0x00[0x28];
    Buffer_140078610 tFirst;        // 0x28
    char unk0x40[0x90 - 0x40];
    Buffer_140078610 tSecond;       // 0x90
    char unk0xA8[0xD0 - 0xA8];
};

// 0x0000000140078610
void sub_0000000140078610(Entry_140078610* pBegin, Entry_140078610* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        ReleaseBuffer_140078610(pBegin->tSecond);
        ReleaseBuffer_140078610(pBegin->tFirst);
    }
}
