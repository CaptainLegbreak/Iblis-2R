struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

class Heap_140159840
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140605B70(char* pThis);   // 0x0000000140605B70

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
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Object_140622D30
{
    char unk0x000[0x1B0];
    void* p1B0;                         // 0x1B0
    char unk0x1B8[0x1D0 - 0x1B8];
    void* p1D0;                         // 0x1D0
    char unk0x1D8[0x1E0 - 0x1D8];
    Buffer tBuffer;                     // 0x1E0
};

// Destructor: frees the owned buffer at +0x1E0 and the two heap blocks, then runs the base destructor.
// 0x0000000140622D30
void sub_0000000140622D30(Object_140622D30* pThis)
{
    FreeBuffer(pThis->tBuffer);
    if (pThis->p1D0)
        ((Heap_140159840*)((char*)&g_0000000141998D18))->Free(pThis->p1D0);
    if (pThis->p1B0)
        ((Heap_140159840*)((char*)&g_0000000141998D18))->Free(pThis->p1B0);
    sub_0000000140605B70((char*)pThis);
}
