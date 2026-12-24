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

struct D2Object1404817F0Strc;
void sub_00000001404817F0(D2Object1404817F0Strc* pMember);   // 0x00000001404817F0
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Object_140481780
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x28];
    char tMember[0x08];                     // 0x30
};

// Scalar deleting destructor (compiler-made in the original): destroys the member at +0x30, drops to the base
// vtable, then frees the object when asked to.
// 0x0000000140481780
Object_140481780* sub_0000000140481780(Object_140481780* pObject, unsigned int nFlags)
{
    sub_00000001404817F0(reinterpret_cast<D2Object1404817F0Strc*>(pObject->tMember));
    pObject->pVtbl = g_0000000141645A60;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
