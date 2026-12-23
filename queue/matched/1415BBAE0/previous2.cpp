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

struct Map_140900760;
void sub_0000000140900760(Map_140900760* pMap);   // 0x0000000140900760
extern Buffer g_0000000141D0CE00;   // 0x0000000141D0CE00
extern char g_0000000141D0CD80[];   // 0x0000000141D0CD80
extern char g_0000000141D0CDA0[];   // 0x0000000141D0CDA0
extern char g_0000000141D0CDC0[];   // 0x0000000141D0CDC0
extern char g_0000000141D0CDE0[];   // 0x0000000141D0CDE0

// At-exit destructor of a global: a buffer, then four members in reverse order.
// 0x00000001415BBAE0
void sub_00000001415BBAE0()
{
    ReleaseBuffer(g_0000000141D0CE00);
    sub_0000000140900760((Map_140900760*)g_0000000141D0CDE0);
    sub_0000000140900760((Map_140900760*)g_0000000141D0CDC0);
    sub_0000000140900760((Map_140900760*)g_0000000141D0CDA0);
    sub_0000000140900760((Map_140900760*)g_0000000141D0CD80);
}
