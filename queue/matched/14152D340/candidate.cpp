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

struct Map_14088F1C0;
void sub_000000014088F1C0(Map_14088F1C0* pMap);   // 0x000000014088F1C0
extern Buffer g_0000000141C1DC30;   // 0x0000000141C1DC30
extern Map_14088F1C0 g_0000000141C1DBB0;   // 0x0000000141C1DBB0
extern Map_14088F1C0 g_0000000141C1DBD0;   // 0x0000000141C1DBD0
extern char g_0000000141C1DBF0[];   // 0x0000000141C1DBF0
extern Map_14088F1C0 g_0000000141C1DC10;   // 0x0000000141C1DC10

// At-exit destructor of a global: a buffer, then four members in reverse order.
// 0x000000014152D340
void sub_000000014152D340()
{
    ReleaseBuffer(g_0000000141C1DC30);
    sub_000000014088F1C0(&g_0000000141C1DC10);
    sub_000000014088F1C0((Map_14088F1C0*)g_0000000141C1DBF0);
    sub_000000014088F1C0(&g_0000000141C1DBD0);
    sub_000000014088F1C0(&g_0000000141C1DBB0);
}
