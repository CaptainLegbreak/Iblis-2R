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

void sub_0000000140085E30(void* pObject);   // 0x0000000140085E30
// iblis: differs only the object in rcx is passed here; the other unit gives it four parameters
extern char g_0000000141F967F0[];   // 0x0000000141F967F0
extern Buffer g_0000000141F967A8;   // 0x0000000141F967A8
extern Buffer g_0000000141F96740;   // 0x0000000141F96740

// At-exit destructor of a global: one member's destructor, then two buffers.
// 0x00000001415B48B0
void sub_00000001415B48B0()
{
    sub_0000000140085E30(g_0000000141F967F0);
    FreeBuffer(g_0000000141F967A8);
    ReleaseBuffer(g_0000000141F96740);
}
