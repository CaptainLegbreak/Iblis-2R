struct Array_14005CC40;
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
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40
extern const char g_000000014162BF30[];   // 0x000000014162BF30

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001412FD550
void* sub_00000001412FD550(void* pObject, unsigned int nFlags)
{
    sub_000000014005CC40(reinterpret_cast<Array_14005CC40*>(reinterpret_cast<DynArray*>(reinterpret_cast<char*>(pObject) + 0x8)));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014162BF30;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
