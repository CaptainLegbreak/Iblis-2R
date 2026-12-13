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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_00000001417E0FB0[];   // 0x00000001417E0FB0
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
struct Object_141223E30
{
    const void* pVtbl;   // 0x00
    void* pOwner;   // 0x08
    int n10;   // 0x10
    int n14;   // 0x14
    int n18;   // 0x18
    int n1C;   // 0x1C
    unsigned int nTag;   // 0x20
};
// 0x0000000141223E30
Object_141223E30* sub_0000000141223E30()
{
    Object_141223E30* pObject = (Object_141223E30*)GetAllocator()->Alloc(0x28, 16);
    if (pObject)
    {
        pObject->pVtbl = g_00000001417E0FB0;
        pObject->nTag = 0x656E5553;
        pObject->pOwner = 0;
        pObject->n14 = 0;
        pObject->n18 = 0;
        pObject->n1C = 0;
        pObject->n10 = 0;
        return pObject;
    }
    return 0;
}
