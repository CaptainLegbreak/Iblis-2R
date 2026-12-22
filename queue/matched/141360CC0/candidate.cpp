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

extern const char g_000000014175CFD0[];   // 0x000000014175CFD0
extern const char g_000000014180A990[];   // 0x000000014180A990
extern const char g_0000000141737BC8[];   // 0x0000000141737BC8
struct Owner_141360CC0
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
struct Block_141360CC0
{
    const void* pVtbl;                      // 0x00
    int nBlock;                             // 0x08
    Owner_141360CC0* pOwner;              // 0x10

    ~Block_141360CC0()
    {
        pVtbl = g_000000014180A990;
        pOwner->Release(nBlock);
    }
};
void sub_0000000140069240(void* pMember);   // 0x0000000140069240
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001413CB8F0(void* pMember);   // 0x00000001413CB8F0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000141360E70(void* pMember);   // 0x0000000141360E70
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000141360D90(void* pMember);   // 0x0000000141360D90
// iblis: differs this unit's own view of the types; same registers and sizes
void Member_140079D20(void* pMember);   // 0x0000000140085E30
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_141360CC0
{
    const void* pVtbl;                      // 0x00
    Block_141360CC0 tBlock;               // 0x08
    char unk0x20[0x28];
    const void* pSecondVtbl;                // 0x48
    char unk0x50[8];
    char aFirst[0x20];                      // 0x58
    char aSecond[0x20];                     // 0x78
    char aThird[0x120];                     // 0x98
    char aFourth[0xF0];                     // 0x1B8
    char aFifth[0xE0];                      // 0x2A8
    char aSixth[1];                         // 0x388
};

// 0x0000000141360CC0
Object_141360CC0* sub_0000000141360CC0(Object_141360CC0* pObject, unsigned int nFlags)
{
    sub_0000000140069240(pObject->aSixth);
    sub_00000001413CB8F0(pObject->aFifth);
    sub_0000000141360E70(pObject->aFourth);
    sub_0000000141360D90(pObject->aThird);
    Member_140079D20(pObject->aSecond);
    Member_140079D20(pObject->aFirst);
    pObject->pSecondVtbl = g_000000014175CFD0;
    // non-original: the lambda keeps the block's loads behind the store above
    [&]() { pObject->tBlock.~Block_141360CC0(); }();
    pObject->pVtbl = g_0000000141737BC8;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
