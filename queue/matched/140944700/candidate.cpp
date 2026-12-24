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
static DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
static IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141674278[];   // 0x0000000141674278

struct Object_140944700
{
    const void* pVtbl;                          // 0x000
    char unk0x008[0x120 - 0x8];
    void* p120;                                 // 0x120
};

void* sub_0000000140944790(Object_140944700* pObject);   // 0x0000000140944790
void sub_0000000140944CF0(void* pUnused, void* pEntry);   // 0x0000000140944CF0
// iblis: differs this unit uses the type it needs of it
void sub_0000000140940BC0(Object_140944700* pObject);   // 0x0000000140940BC0

// Scalar deleting destructor.
// 0x0000000140944700
Object_140944700* sub_0000000140944700(Object_140944700* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141674278;
    if (pObject->p120)
    {
        sub_0000000140944CF0(nullptr, sub_0000000140944790(pObject));
        pObject->p120 = nullptr;
    }
    sub_0000000140940BC0(pObject);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
