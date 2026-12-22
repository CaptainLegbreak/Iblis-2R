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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void sub_000000014005F410(void* pObject);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the element

struct Element_1407E2800
{
    char aData[0x10];

    ~Element_1407E2800() { sub_000000014005F410(this); }
};

// Destroys a counted array from its last element to its first and frees its block.
// 0x00000001407E2800
void* sub_00000001407E2800(Element_1407E2800* pArray)
{
    struct { unsigned long long v; } nCountHeld;   // non-original: a one-member struct decides the register
    nCountHeld.v = reinterpret_cast<unsigned long long*>(pArray)[-1];
    struct { void* v; } pBlockHeld;   // non-original: a one-member struct decides the register
    pBlockHeld.v = reinterpret_cast<void*>(reinterpret_cast<unsigned long long>(pArray) - 8);
    struct { Element_1407E2800* v; } pElementHeld;   // non-original: a one-member struct decides the register
    pElementHeld.v = pArray + nCountHeld.v;
    for (; nCountHeld.v; --nCountHeld.v)
    {
        --pElementHeld.v;
        pElementHeld.v->~Element_1407E2800();
    }
    IAllocator* pAllocator = GetAllocator();
    if (pBlockHeld.v)
        pAllocator->Free(pBlockHeld.v);
    return pBlockHeld.v;
}
