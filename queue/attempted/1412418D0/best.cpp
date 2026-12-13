struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_00000001417E41A0[];   // 0x00000001417E41A0

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
struct Object
{
    const void* pVtbl;
    void* volatile pFirst;
    void* volatile pSecond;
};

// Allocates a new object through the default allocator and clears it.
// 0x00000001412418D0
Object* sub_00000001412418D0()
{
    Object* pObject = (Object*)GetAllocator()->Alloc(0x18, 0x10);
    if (!pObject)
        return 0;
    pObject->pFirst = 0;
    pObject->pVtbl = g_00000001417E41A0;
    pObject->pSecond = 0;
    return pObject;
}
