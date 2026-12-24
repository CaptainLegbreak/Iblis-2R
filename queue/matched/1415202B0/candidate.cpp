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

struct Array_14009FCC0;
void sub_000000014009FCC0(Array_14009FCC0* pArray);   // 0x000000014009FCC0
struct Array_14005CC40;
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40
struct Node_14009FE80;
struct Tree_14009FE80
{
    Node_14009FE80* pRoot;
    void Erase(Node_14009FE80* pNode);   // 0x000000014009FE80
};
extern void* g_141E8A850;   // 0x0000000141E8A850
extern Buffer g_0000000141E8A8B0;   // 0x0000000141E8A8B0
extern char g_141E8A7C8[];   // 0x0000000141E8A7C8
// iblis: differs the array object as a whole, passed by address
extern char g_141E8A7E8[];   // 0x0000000141E8A7E8
// iblis: differs the array object as a whole, passed by address
extern char g_141E8A808[];   // 0x0000000141E8A808
// iblis: differs the array object as a whole, passed by address
struct BlockA;
extern BlockA g_0000000141E8A830;   // 0x0000000141E8A830

// At-exit destructor of a global: a buffer, a tree, then four members in reverse order.
// 0x00000001415202B0
void sub_00000001415202B0()
{
    FreeBuffer(g_0000000141E8A8B0);
    reinterpret_cast<Tree_14009FE80&>(g_141E8A850).Erase(static_cast<Node_14009FE80*>(g_141E8A850));
    sub_000000014005CC40(reinterpret_cast<Array_14005CC40*>((char*)&g_0000000141E8A830));
    sub_000000014005CC40(reinterpret_cast<Array_14005CC40*>(g_141E8A808));
    sub_000000014005CC40(reinterpret_cast<Array_14005CC40*>(g_141E8A7E8));
    sub_000000014009FCC0(reinterpret_cast<Array_14009FCC0*>(g_141E8A7C8));
}
