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

struct Handle_0000000140FA82B0;
void sub_00000001409B2840(Handle_0000000140FA82B0* pHandle);   // 0x00000001409B2840
struct Holder_140F15D10;
void sub_0000000140F15D10(Holder_140F15D10* pMember);   // 0x0000000140F15D10

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140FBE010
void* sub_0000000140FBE010(void* pObject, unsigned int nFlags)
{
    sub_00000001409B2840(reinterpret_cast<Handle_0000000140FA82B0*>(reinterpret_cast<char*>(pObject) + 0x30));
    sub_0000000140F15D10(reinterpret_cast<Holder_140F15D10*>(pObject));
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
