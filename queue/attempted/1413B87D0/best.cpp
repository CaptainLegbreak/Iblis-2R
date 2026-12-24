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
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}
struct Object_1413B87D0
{
    char _unk0x0[0x98];
};
void sub_00000001413B7B70(Object_1413B87D0* pObject);   // 0x00000001413B7B70

// Scalar deleting destructor reached through a secondary base at +0x98: destroys the full object, then frees it when bit 0 is set.
// 0x00000001413B87D0
Object_1413B87D0* sub_00000001413B87D0(char* pThis, unsigned int nFlags)
{
    Object_1413B87D0* pObject = reinterpret_cast<Object_1413B87D0*>(pThis - 0x98);
    sub_00000001413B7B70(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject != nullptr)
        {
            void** pVtbl = *(void***)pAllocator;
            ((void (*)(IAllocator*, void*))pVtbl[4])(pAllocator, pObject);
        }
    }
    return pObject;
}
