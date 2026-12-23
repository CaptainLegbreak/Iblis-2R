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

struct Array_1400B0AD0;
void sub_00000001400B0AD0(Array_1400B0AD0* pArray);   // 0x00000001400B0AD0
struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30
struct Node_1400B0C90;
struct Tree_1400B0C90
{
    Node_1400B0C90* pRoot;
    void Erase(Node_1400B0C90* pNode);   // 0x00000001400B0C90
};
extern void* g_141F79C60;   // 0x0000000141F79C60
extern char* g_0000000141F79CC0;   // 0x0000000141F79CC0
// iblis: differs this unit frees the whole buffer object, not only its data pointer
struct U64;
extern U64 g_0000000141F79BD8;   // 0x0000000141F79BD8
// iblis: differs the array object as a whole, passed by address
extern U64 g_0000000141F79BF8;   // 0x0000000141F79BF8
// iblis: differs the array object as a whole, passed by address
extern U64 g_0000000141F79C18;   // 0x0000000141F79C18
// iblis: differs the array object as a whole, passed by address
struct BlockA;
extern BlockA g_0000000141F79C40;   // 0x0000000141F79C40
// iblis: differs the array object as a whole, passed by address

// At-exit destructor of a global: a buffer, a tree, then four members in reverse order.
// 0x00000001415AE9B0
void sub_00000001415AE9B0()
{
    FreeBuffer((*(Buffer*)&g_0000000141F79CC0));
    reinterpret_cast<Tree_1400B0C90&>(g_141F79C60).Erase(static_cast<Node_1400B0C90*>(g_141F79C60));
    sub_000000014005CC30(reinterpret_cast<Array_14005CC30*>((char*)&g_0000000141F79C40));
    sub_000000014005CC30(reinterpret_cast<Array_14005CC30*>((char*)&g_0000000141F79C18));
    sub_000000014005CC30(reinterpret_cast<Array_14005CC30*>((char*)&g_0000000141F79BF8));
    sub_00000001400B0AD0(reinterpret_cast<Array_1400B0AD0*>((char*)&g_0000000141F79BD8));
}
