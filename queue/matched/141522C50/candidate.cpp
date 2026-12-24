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

extern Buffer g_0000000141D256B0;   // 0x0000000141D256B0
extern Buffer g_0000000141D256D8;   // 0x0000000141D256D8

// At-exit destructor of a global holding two buffers (released in reverse order).
// 0x0000000141522C50
void sub_0000000141522C50()
{
    ReleaseBuffer(g_0000000141D256D8);
    ReleaseBuffer(g_0000000141D256B0);
}
