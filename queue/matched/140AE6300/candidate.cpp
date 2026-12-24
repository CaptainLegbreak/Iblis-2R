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

struct Object_140AE6210;
void sub_0000000140AE6210(Object_140AE6210* pObject);   // 0x0000000140AE6210
extern const char g_0000000141690AD0[];   // 0x0000000141690AD0

struct Object_140AE6300
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x48];
    IAllocator* pAllocator;                 // 0x50
    void* pBuffer;                          // 0x58
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, gives the buffer at +0x58 back to
// the object's own allocator, runs the base destructor, then frees the object when asked to.
// 0x0000000140AE6300
Object_140AE6300* sub_0000000140AE6300(Object_140AE6300* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141690AD0;
    pObject->pAllocator->Free(pObject->pBuffer);
    sub_0000000140AE6210((Object_140AE6210*)pObject);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
