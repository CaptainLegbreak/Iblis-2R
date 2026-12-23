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

struct DynArray;
void sub_000000014005CC30(DynArray* pArray);   // 0x000000014005CC30
struct Object_1407FFEF0;
void sub_00000001407FFEF0(Object_1407FFEF0* pThis);   // 0x00000001407FFEF0
extern const char g_00000001417612E0[];   // 0x00000001417612E0

struct Object_1409B59E0
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x50];
    char tArray[0x18];                      // 0x58
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, destroys the array at +0x58 and
// the base, then frees the object when asked to.
// 0x00000001409B59E0
Object_1409B59E0* sub_00000001409B59E0(Object_1409B59E0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417612E0;
    sub_000000014005CC30(reinterpret_cast<DynArray*>(pObject->tArray));
    sub_00000001407FFEF0((Object_1407FFEF0*)pObject);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
