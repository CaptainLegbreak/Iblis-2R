// Scalar deleting destructor: destroys its members and gives its block back.
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1413321C0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
inline void Release_1413321C0(Buffer_1413321C0* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

extern const char g_0000000141718768[];   // 0x0000000141718768
extern const char g_00000001418044C8[];   // 0x00000001418044C8
extern const char g_000000014175FD70[];   // 0x000000014175FD70
struct Owner_1413321C0
{
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void Release(int nBlock);       // +0x40
};
struct Block_1413321C0
{
    const void* pVtbl;                      // 0x00
    int nBlock;                             // 0x08
    Owner_1413321C0* pOwner;              // 0x10

    ~Block_1413321C0()
    {
        pVtbl = g_00000001418044C8;
        pOwner->Release(nBlock);
    }
};
void sub_0000000140095510(void* pMember);   // 0x0000000140095510
// iblis: differs this unit's own view of the types; same registers and sizes
void Member_140079D20(void* pMember);   // 0x0000000140085E30
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_1413321C0
{
    const void* pVtbl;                      // 0x00
    Block_1413321C0 tBlock;               // 0x08
    char unk0x20[0x10];
    const void* pSecondVtbl;                // 0x30
    char unk0x38[8];
    char aFirst[0x20];                      // 0x40
    char aSecond[0x20];                     // 0x60
    Buffer_1413321C0 tBuffer;             // 0x80
};

// 0x00000001413321C0
Object_1413321C0* sub_00000001413321C0(Object_1413321C0* pObject, unsigned int nFlags)
{
    Release_1413321C0(&pObject->tBuffer);
    sub_0000000140095510(pObject->aSecond);
    Member_140079D20(pObject->aFirst);
    pObject->pSecondVtbl = g_0000000141718768;
    // non-original: the lambda keeps the block's loads behind the store above
    [&]() { pObject->tBlock.~Block_1413321C0(); }();
    pObject->pVtbl = g_000000014175FD70;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
