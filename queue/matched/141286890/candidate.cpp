struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

void Member_14006EFD0(char* pThis);   // 0x0000000140077120
// iblis: differs the destructor takes only its object; the four-argument declarations come from other call sites
// The retail linker folded two identical vtables onto one address; the code still loads each separately.
extern void* g_00000001416872C0[];   // 0x00000001416872C0
extern const char g_00000001416872C0_Second[];   // 0x00000001416872C0

struct Object_141286890
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x08];
    const void* pSecondVtbl;                // 0x10
    char _unk0x18[0x08];
    char tMember[0x20];                     // 0x20
};

// Scalar deleting destructor (compiler-made in the original): destroys the member at +0x20, sets both vtables to
// the base one, then frees the object when asked to.
// 0x0000000141286890
Object_141286890* sub_0000000141286890(Object_141286890* pObject, unsigned int nFlags)
{
    Member_14006EFD0(pObject->tMember);
    pObject->pSecondVtbl = g_00000001416872C0_Second;
    pObject->pVtbl = (const char*)g_00000001416872C0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
