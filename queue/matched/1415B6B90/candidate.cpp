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

struct List_140661A20;
void sub_0000000140661A20(List_140661A20* pList);   // 0x0000000140661A20
struct Deque_14065AD90
{
    void Free();   // 0x000000014065AD90
};
void sub_0000000140662490(void* pObject);   // 0x0000000140662490
void sub_0000000140662180(void* pObject);   // 0x0000000140662180
void sub_0000000140661E40(void* pObject);   // 0x0000000140661E40
extern Buffer g_000000014205FC28;   // 0x000000014205FC28
extern char g_000000014205FC08[];   // 0x000000014205FC08
extern char g_000000014205FBF0[];   // 0x000000014205FBF0
extern char g_000000014205FBD0[];   // 0x000000014205FBD0
extern char g_000000014205F308[];   // 0x000000014205F308
extern char g_000000014205BBC0[];   // 0x000000014205BBC0
extern char g_0000000142058478[];   // 0x0000000142058478
extern Buffer g_0000000142056460;   // 0x0000000142056460
extern char g_0000000141F9C168[];   // 0x0000000141F9C168

// At-exit destructor of a large global: its members in reverse order.
// 0x00000001415B6B90
void sub_00000001415B6B90()
{
    FreeBuffer(g_000000014205FC28);
    sub_0000000140661A20((List_140661A20*)g_000000014205FC08);
    sub_0000000140661A20((List_140661A20*)g_000000014205FBF0);
    ((Deque_14065AD90*)g_000000014205FBD0)->Free();
    sub_0000000140662490(g_000000014205F308);
    sub_0000000140662180(g_000000014205BBC0);
    sub_0000000140662180(g_0000000142058478);
    ReleaseBuffer(g_0000000142056460);
    sub_0000000140661E40(g_0000000141F9C168);
}
