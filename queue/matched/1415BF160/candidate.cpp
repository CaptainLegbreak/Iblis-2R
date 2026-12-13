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

struct Entry_00000001415BF160
{
    Buffer buffer;
    char aRest[0x80];
};

struct EntryArray_00000001415BF160
{
    Entry_00000001415BF160* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};
extern EntryArray_00000001415BF160 g_0000000141E53B38;   // 0x0000000141E53B38

// At-exit destructor of a global array whose entries own a buffer.
// 0x00000001415BF160
void sub_00000001415BF160()
{
    Entry_00000001415BF160* pEnd = g_0000000141E53B38.pData + g_0000000141E53B38.nCount;
    for (Entry_00000001415BF160* pEntry = g_0000000141E53B38.pData; pEntry != pEnd; ++pEntry)
        FreeBuffer(pEntry->buffer);
    if (!(g_0000000141E53B38.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141E53B38.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141E53B38.pData = nullptr;
    }
}
