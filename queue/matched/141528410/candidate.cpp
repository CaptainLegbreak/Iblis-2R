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

struct List_1405F2060;
void sub_00000001405F2060(List_1405F2060* pList);   // 0x00000001405F2060
struct Deque_1405EB440
{
    void Free();   // 0x00000001405EB440
};
void sub_00000001405F2B50(void* pObject);   // 0x00000001405F2B50
void sub_00000001405F2840(void* pObject);   // 0x00000001405F2840
void sub_00000001405F2500(void* pObject);   // 0x00000001405F2500
extern Buffer g_0000000141F70818;   // 0x0000000141F70818
extern char g_0000000141F707F8[];   // 0x0000000141F707F8
extern char g_0000000141F707E0[];   // 0x0000000141F707E0
extern char g_0000000141F707C0[];   // 0x0000000141F707C0
extern char g_0000000141F6FEF8[];   // 0x0000000141F6FEF8
extern char g_0000000141F6C7B0[];   // 0x0000000141F6C7B0
extern char g_0000000141F69068[];   // 0x0000000141F69068
extern Buffer g_0000000141F67050;   // 0x0000000141F67050
extern char g_0000000141EACD58[];   // 0x0000000141EACD58

// At-exit destructor of a large global: its members in reverse order.
// 0x0000000141528410
void sub_0000000141528410()
{
    FreeBuffer(g_0000000141F70818);
    sub_00000001405F2060((List_1405F2060*)g_0000000141F707F8);
    sub_00000001405F2060((List_1405F2060*)g_0000000141F707E0);
    ((Deque_1405EB440*)g_0000000141F707C0)->Free();
    sub_00000001405F2B50(g_0000000141F6FEF8);
    sub_00000001405F2840(g_0000000141F6C7B0);
    sub_00000001405F2840(g_0000000141F69068);
    ReleaseBuffer(g_0000000141F67050);
    sub_00000001405F2500(g_0000000141EACD58);
}
