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

struct BufferArray_00000001415227E0
{
    Buffer* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};
extern BufferArray_00000001415227E0 g_0000000141D25630;   // 0x0000000141D25630

// At-exit destructor of a global array of buffers.
// 0x00000001415227E0
void sub_00000001415227E0()
{
    Buffer* pEnd = g_0000000141D25630.pData + g_0000000141D25630.nCount;
    for (Buffer* pBuffer = g_0000000141D25630.pData; pBuffer != pEnd; ++pBuffer)
        ReleaseBuffer(*pBuffer);
    if (!(g_0000000141D25630.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141D25630.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141D25630.pData = nullptr;
    }
}
