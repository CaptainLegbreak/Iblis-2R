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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_1412AB690
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
inline void Release_1412AB690(Buffer_1412AB690* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

extern const char g_000000014162BF30[];   // 0x000000014162BF30
extern char g_0000000141717598[];   // 0x0000000141717598
extern const char g_0000000141672B70[];   // 0x0000000141672B70
struct Owner_1412AB690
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
struct Block_1412AB690
{
    const void* pVtbl;                      // 0x00
    int nBlock;                             // 0x08
    Owner_1412AB690* pOwner;              // 0x10

    ~Block_1412AB690()
    {
        pVtbl = g_0000000141717598;
        pOwner->Release(nBlock);
    }
};
void sub_0000000140084B00(void* pMember);   // 0x0000000140084B00
// iblis: differs this unit's own view of the types; same registers and sizes
void Member_14006EFD0(void* pMember);   // 0x0000000140077120
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_1412AB690
{
    const void* pVtbl;                      // 0x00
    Block_1412AB690 tBlock;               // 0x08
    char unk0x20[0x10];
    const void* pSecondVtbl;                // 0x30
    char unk0x38[8];
    char aFirst[0x28];                      // 0x40
    char aSecond[0x20];                     // 0x68
    Buffer_1412AB690 tBuffer;             // 0x88
};

// 0x00000001412AB690
Object_1412AB690* sub_00000001412AB690(Object_1412AB690* pObject, unsigned int nFlags)
{
    Release_1412AB690(&pObject->tBuffer);
    sub_0000000140084B00(pObject->aSecond);
    Member_14006EFD0(pObject->aFirst);
    pObject->pSecondVtbl = g_000000014162BF30;
    // non-original: the lambda keeps the block's loads behind the store above
    [&]() { pObject->tBlock.~Block_1412AB690(); }();
    pObject->pVtbl = g_0000000141672B70;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
