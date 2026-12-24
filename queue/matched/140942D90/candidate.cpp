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

struct DynArray;
void sub_000000014005CC40(DynArray* pArray);   // 0x000000014005CC40
struct Object_14078EDD0;
void sub_000000014078EDD0(Object_14078EDD0* pThis);   // 0x000000014078EDD0
extern const char g_00000001416740E8[];   // 0x00000001416740E8

struct Object_140942D90
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x50];
    char tArray[0x18];                      // 0x58
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, destroys the array at +0x58 and
// the base, then frees the object when asked to.
// 0x0000000140942D90
Object_140942D90* sub_0000000140942D90(Object_140942D90* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416740E8;
    sub_000000014005CC40(reinterpret_cast<DynArray*>(pObject->tArray));
    sub_000000014078EDD0((Object_14078EDD0*)pObject);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
