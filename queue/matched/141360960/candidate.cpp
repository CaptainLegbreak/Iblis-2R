struct Map_140069240;
// Destructor body: frees the buffer at 0x58, destroys the member at 0x38 (0x140069240), frees the buffer at 0x08,
// then installs the base vtable.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
extern const char g_000000014175FD70[];   // 0x000000014175FD70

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

struct Object_0000000141360960
{
    const void* volatile pVtbl;   // volatile stands in for the compiler-written vptr
    Buffer tFirst;                          // 0x08
    char aPad20[0x18];
    char tMember[0x20];                     // 0x38
    Buffer tSecond;                         // 0x58
};

// 0x0000000141360960
void sub_0000000141360960(Object_0000000141360960* pThis)
{
    FreeBuffer(pThis->tSecond);
    sub_0000000140069240(reinterpret_cast<Map_140069240*>(pThis->tMember));
    FreeBuffer(pThis->tFirst);
    pThis->pVtbl = g_000000014175FD70;
}
