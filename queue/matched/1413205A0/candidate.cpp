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

extern const char g_00000001417167D8[];   // 0x00000001417167D8
extern char g_000000014162FB10[];   // 0x000000014162FB10
// The linker folded two identical tables onto one address; the code still loads each separately.
extern const char g_000000014162FB10_Second[];   // 0x000000014162FB10
struct Owner_1413205A0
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
void Member_14006EFD0(void* pMember);   // 0x0000000140077120
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_1413205A0
{
    const void* pVtbl;                      // 0x00
    int nBlock;                             // 0x08
    struct Owner_1413205A0* pOwner;       // 0x10
    char unk0x18[0x28];
    const void* pBlockVtbl;                 // 0x40
    char unk0x48[8];
    char aMember[1];                        // 0x50
};

// 0x00000001413205A0
Object_1413205A0* sub_00000001413205A0(Object_1413205A0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417167D8;
    Member_14006EFD0(pObject->aMember);
    pObject->pBlockVtbl = g_000000014162FB10_Second;
    // non-original: the lambda keeps the loads behind the store above
    [&]() { pObject->pOwner->Release(pObject->nBlock); }();
    pObject->pVtbl = g_000000014162FB10;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
