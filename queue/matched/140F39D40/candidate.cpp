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

struct Handle_0000000140F23F80;
void sub_000000014093FBF0(Handle_0000000140F23F80* pHandle);   // 0x000000014093FBF0
struct Holder_140E919E0;
void sub_0000000140E919E0(Holder_140E919E0* pMember);   // 0x0000000140E919E0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140F39D40
void* sub_0000000140F39D40(void* pObject, unsigned int nFlags)
{
    sub_000000014093FBF0(reinterpret_cast<Handle_0000000140F23F80*>(reinterpret_cast<char*>(pObject) + 0x30));
    sub_0000000140E919E0(reinterpret_cast<Holder_140E919E0*>(pObject));
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
