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

struct sub_0000000140064930_Slot
{
    unsigned long long nTagged;             // 0x00
};

struct Entry_0000000141545C30
{
    sub_0000000140064930_Slot slot;         // 0x00: released by sub_140064930
    char aRest[0x20];
};

void sub_0000000140064930(sub_0000000140064930_Slot* pSlot);   // 0x0000000140064930
void sub_0000000140C08960(void* pObject);   // 0x0000000140C08960
extern Buffer g_0000000142529AE8;   // 0x0000000142529AE8
extern bool g_0000000142529C00;   // 0x0000000142529C00
extern Entry_0000000141545C30 g_0000000142529428[0x2B];   // 0x0000000142529428
extern char g_00000001425255B8[];   // 0x00000001425255B8
extern bool g_00000001425255B0;   // 0x00000001425255B0
extern bool g_00000001425255A0;   // 0x00000001425255A0
extern bool g_0000000142525590;   // 0x0000000142525590

// At-exit destructor of a global: an optional buffer, a fixed array of 43 entries in reverse, then a member.
// 0x0000000141545C30
void sub_0000000141545C30()
{
    if (g_0000000142529C00)
        FreeBuffer(g_0000000142529AE8);
    g_0000000142529C00 = false;
    Entry_0000000141545C30* pEntry = g_0000000142529428 + 0x2B;
    for (unsigned long long n = 0x2B; n != 0; --n)
        sub_0000000140064930(&(--pEntry)->slot);
    sub_0000000140C08960(g_00000001425255B8);
    g_00000001425255B0 = false;
    g_00000001425255A0 = false;
    g_0000000142525590 = false;
}
