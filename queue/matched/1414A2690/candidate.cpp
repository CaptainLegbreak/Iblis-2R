// iblis: eh:sc
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        _ReadWriteBarrier();
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern const char g_00000001417350B0[];   // 0x00000001417350B0
struct Object_1414A2690
{
    const void* pVtbl;
};

// 0x00000001414A2690
Object_1414A2690* sub_00000001414A2690(Object_1414A2690* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_00000001417350B0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
