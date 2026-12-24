// Scalar deleting destructor: destroys the part at 0x30.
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

extern const char g_00000001416C1478[];   // 0x00000001416C1478
extern const char g_000000014162BF30[];   // 0x000000014162BF30
void sub_0000000140E681C0(void* pPart);   // 0x0000000140E681C0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000140778900(void* pMember);   // 0x0000000140778900
// iblis: differs this unit's own view of the types; same registers and sizes
struct Member_140E64E50
{
    void* p;

    ~Member_140E64E50() { sub_0000000140778900(this); }
};
// A part with a destructor of its own and a member behind it.
struct Part_140E64E50
{
    char aData[0xC0];                       // 0x00
    Member_140E64E50 tMember;             // 0xC0

    ~Part_140E64E50() { sub_0000000140E681C0(this); }
};

struct Object_140E64E50
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x28];
    Part_140E64E50 tPart;                 // 0x30
};

// 0x0000000140E64E50
Object_140E64E50* sub_0000000140E64E50(Object_140E64E50* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416C1478;
    pObject->tPart.~Part_140E64E50();
    pObject->pVtbl = g_000000014162BF30;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
