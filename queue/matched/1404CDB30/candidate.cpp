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

struct D2Object1404CDBA0Strc;
void sub_00000001404CDBA0(D2Object1404CDBA0Strc* pMember);   // 0x00000001404CDBA0
extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Object_1404CDB30
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x28];
    char tMember[0x08];                     // 0x30
};

// Scalar deleting destructor (compiler-made in the original): destroys the member at +0x30, drops to the base
// vtable, then frees the object when asked to.
// 0x00000001404CDB30
Object_1404CDB30* sub_00000001404CDB30(Object_1404CDB30* pObject, unsigned int nFlags)
{
    sub_00000001404CDBA0(reinterpret_cast<D2Object1404CDBA0Strc*>(pObject->tMember));
    pObject->pVtbl = g_00000001417320E0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
