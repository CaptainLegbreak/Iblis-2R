struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
        sub_0000000140B3AC60()->Free(pMemory);
        buffer.pData = nullptr;
    }
}

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Entry_00000001415309C0
{
    Buffer buffer;
    char aRest[0x80];
};

struct EntryArray_00000001415309C0
{
    Entry_00000001415309C0* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};
extern EntryArray_00000001415309C0 g_0000000141D64790;   // 0x0000000141D64790

// At-exit destructor of a global array whose entries own a buffer.
// 0x00000001415309C0
void sub_00000001415309C0()
{
    Entry_00000001415309C0* pEnd = g_0000000141D64790.pData + g_0000000141D64790.nCount;
    for (Entry_00000001415309C0* pEntry = g_0000000141D64790.pData; pEntry != pEnd; ++pEntry)
        FreeBuffer(pEntry->buffer);
    if (!(g_0000000141D64790.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141D64790.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141D64790.pData = nullptr;
    }
}
