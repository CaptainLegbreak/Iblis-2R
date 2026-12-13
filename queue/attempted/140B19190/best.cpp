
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        IAllocator* pDefault = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
        g_0000000141F2E780 = pDefault;
        return pDefault;
    }
    return g_0000000141F2E780;
}
struct Object_140B19190
{
    const void* pVtbl;
};
extern const char g_000000014173CBA8[];   // 0x000000014173CBA8

// 0x0000000140B19190
Object_140B19190* sub_0000000140B19190(Object_140B19190* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014173CBA8;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
