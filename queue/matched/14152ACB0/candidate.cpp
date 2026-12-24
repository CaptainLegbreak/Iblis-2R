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

struct Owner_140209870;
void sub_0000000140209870(Owner_140209870* pThis);   // 0x0000000140209870
extern Owner_140209870 g_0000000141D3A058;   // 0x0000000141D3A058
extern Buffer g_0000000141D3A040;   // 0x0000000141D3A040
extern Buffer g_0000000141D3A010;   // 0x0000000141D3A010

// At-exit destructor of a global: one member's destructor, then two buffers.
// 0x000000014152ACB0
void sub_000000014152ACB0()
{
    sub_0000000140209870(&g_0000000141D3A058);
    ReleaseBuffer(g_0000000141D3A040);
    ReleaseBuffer(g_0000000141D3A010);
}
