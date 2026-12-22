// Scalar deleting destructor: destroys the member at 0x50, then gives the block at 0x10 back.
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

extern const char g_0000000141803728[];   // 0x0000000141803728
extern const char g_000000014171B3F0[];   // 0x000000014171B3F0
// The linker folded two identical tables onto one address; the code still loads each separately.
extern const char g_000000014171B3F0_Second[];   // 0x000000014171B3F0
struct Owner_1413AFDC0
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
void Member_140079D20(void* pMember);   // 0x0000000140085E30
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_1413AFDC0
{
    const void* pVtbl;                      // 0x00
    int nBlock;                             // 0x08
    struct Owner_1413AFDC0* pOwner;       // 0x10
    char unk0x18[0x28];
    const void* pBlockVtbl;                 // 0x40
    char unk0x48[8];
    char aMember[1];                        // 0x50
};

// 0x00000001413AFDC0
Object_1413AFDC0* sub_00000001413AFDC0(Object_1413AFDC0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141803728;
    Member_140079D20(pObject->aMember);
    pObject->pBlockVtbl = g_000000014171B3F0_Second;
    // non-original: the lambda keeps the loads behind the store above
    [&]() { pObject->pOwner->Release(pObject->nBlock); }();
    pObject->pVtbl = g_000000014171B3F0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
