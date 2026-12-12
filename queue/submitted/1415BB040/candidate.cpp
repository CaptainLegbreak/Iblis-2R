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

void sub_000000014085B950(void* pObject);   // 0x000000014085B950
extern Buffer g_0000000141D0CA40;   // 0x0000000141D0CA40
extern char g_0000000141D0B978[];   // 0x0000000141D0B978
extern Buffer g_0000000141D0B698;   // 0x0000000141D0B698

// At-exit destructor of a global: a buffer, a member, then another buffer.
// 0x00000001415BB040
void sub_00000001415BB040()
{
    ReleaseBuffer(g_0000000141D0CA40);
    sub_000000014085B950(g_0000000141D0B978);
    ReleaseBuffer(g_0000000141D0B698);
}
