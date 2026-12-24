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

void sub_00000001407EA7A0(void* pObject);   // 0x00000001407EA7A0
extern Buffer g_0000000141C1D870;   // 0x0000000141C1D870
extern char g_0000000141C1C7A8[];   // 0x0000000141C1C7A8
extern Buffer g_0000000141C1C4C8;   // 0x0000000141C1C4C8

// At-exit destructor of a global: a buffer, a member, then another buffer.
// 0x000000014152C8A0
void sub_000000014152C8A0()
{
    ReleaseBuffer(g_0000000141C1D870);
    sub_00000001407EA7A0(g_0000000141C1C7A8);
    ReleaseBuffer(g_0000000141C1C4C8);
}
