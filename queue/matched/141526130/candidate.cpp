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

void Member_14006EFD0(void* pObject);   // 0x0000000140077120
// iblis: differs only the object in rcx is passed here; the other unit gives it four parameters
extern char g_0000000141EA73E0[];   // 0x0000000141EA73E0
extern Buffer g_0000000141EA7398;   // 0x0000000141EA7398
extern Buffer g_0000000141EA7330;   // 0x0000000141EA7330

// At-exit destructor of a global: one member's destructor, then two buffers.
// 0x0000000141526130
void sub_0000000141526130()
{
    Member_14006EFD0(g_0000000141EA73E0);
    FreeBuffer(g_0000000141EA7398);
    ReleaseBuffer(g_0000000141EA7330);
}
