// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct Object
{
    const void* pVtbl;
    char aMembers[0x40];
};
extern const char g_00000001417F90B8[];   // 0x00000001417F90B8
extern const char g_00000001417F9050[];   // 0x00000001417F9050
struct Table_14084BAD0;
void sub_0000000140A7CCF0(Table_14084BAD0* pThis);   // 0x000000014084BAD0

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
// 0x0000000141339DC0
Object* sub_0000000141339DC0(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417F90B8;
    sub_0000000140A7CCF0((Table_14084BAD0*)&pObject->aMembers[0x0]);
    pObject->pVtbl = g_00000001417F9050;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
