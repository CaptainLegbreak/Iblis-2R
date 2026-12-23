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

struct Owner_14024EBE0;
void sub_000000014024EBE0(Owner_14024EBE0* pThis);   // 0x000000014024EBE0
extern char g_0000000141E292D8[];   // 0x0000000141E292D8
extern Buffer g_0000000141E292C0;   // 0x0000000141E292C0
extern Buffer g_0000000141E29290;   // 0x0000000141E29290

// At-exit destructor of a global: one member's destructor, then two buffers.
// 0x00000001415B9420
void sub_00000001415B9420()
{
    sub_000000014024EBE0((Owner_14024EBE0*)g_0000000141E292D8);
    ReleaseBuffer(g_0000000141E292C0);
    ReleaseBuffer(g_0000000141E29290);
}
