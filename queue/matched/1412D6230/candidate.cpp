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

extern const char g_0000000141670118[];   // 0x0000000141670118
extern const char g_000000014171DA28[];   // 0x000000014171DA28
extern const char g_00000001416697B8[];   // 0x00000001416697B8
struct Owner_1412D6230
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
struct Block_1412D6230
{
    const void* pVtbl;                      // 0x00
    int nBlock;                             // 0x08
    Owner_1412D6230* pOwner;              // 0x10

    ~Block_1412D6230()
    {
        pVtbl = g_000000014171DA28;
        pOwner->Release(nBlock);
    }
};
void sub_0000000140063F50(void* pMember);   // 0x0000000140063F50
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_000000014133D490(void* pMember);   // 0x000000014133D490
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001412D63E0(void* pMember);   // 0x00000001412D63E0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001412D6300(void* pMember);   // 0x00000001412D6300
// iblis: differs this unit's own view of the types; same registers and sizes
void Member_14006EFD0(void* pMember);   // 0x0000000140077120
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_1412D6230
{
    const void* pVtbl;                      // 0x00
    Block_1412D6230 tBlock;               // 0x08
    char unk0x20[0x28];
    const void* pSecondVtbl;                // 0x48
    char unk0x50[8];
    char aFirst[0x28];                      // 0x58
    char aSecond[0x20];                     // 0x80
    char aThird[0x120];                     // 0xA0
    char aFourth[0xF0];                     // 0x1C0
    char aFifth[0xD0];                      // 0x2B0
    char aSixth[1];                         // 0x380
};

// 0x00000001412D6230
Object_1412D6230* sub_00000001412D6230(Object_1412D6230* pObject, unsigned int nFlags)
{
    sub_0000000140063F50(pObject->aSixth);
    sub_000000014133D490(pObject->aFifth);
    sub_00000001412D63E0(pObject->aFourth);
    sub_00000001412D6300(pObject->aThird);
    Member_14006EFD0(pObject->aSecond);
    Member_14006EFD0(pObject->aFirst);
    pObject->pSecondVtbl = g_0000000141670118;
    // non-original: the lambda keeps the block's loads behind the store above
    [&]() { pObject->tBlock.~Block_1412D6230(); }();
    pObject->pVtbl = g_00000001416697B8;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
