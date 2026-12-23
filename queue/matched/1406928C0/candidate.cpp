struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

class Heap_1401905A0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_0000000140675420(char* pThis);   // 0x0000000140675420

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Object_1406928C0
{
    char unk0x000[0x1B0];
    void* p1B0;                         // 0x1B0
    char unk0x1B8[0x1D0 - 0x1B8];
    void* p1D0;                         // 0x1D0
    char unk0x1D8[0x1E0 - 0x1D8];
    Buffer tBuffer;                     // 0x1E0
};

// Destructor: frees the owned buffer at +0x1E0 and the two heap blocks, then runs the base destructor.
// 0x00000001406928C0
void sub_00000001406928C0(Object_1406928C0* pThis)
{
    FreeBuffer(pThis->tBuffer);
    if (pThis->p1D0)
        ((Heap_1401905A0*)((char*)&g_0000000141A87F18))->Free(pThis->p1D0);
    if (pThis->p1B0)
        ((Heap_1401905A0*)((char*)&g_0000000141A87F18))->Free(pThis->p1B0);
    sub_0000000140675420((char*)pThis);
}
