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
    if (g_pAllocator) return g_pAllocator;
    g_DefaultAllocator.pVtbl = g_0000000141788AB8;
    g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    return g_pAllocator;
}

void sub_000000014005F410(void* pObject);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the element

struct Element_1407E2890
{
    char aData[0x30];

    ~Element_1407E2890() { sub_000000014005F410(this); }
};

// Destroys a counted array from its last element to its first and frees its block.
// 0x00000001407E2890
void* sub_00000001407E2890(Element_1407E2890* pArray)
{
    unsigned long long nCount = reinterpret_cast<unsigned long long*>(pArray)[-1];
    void* pBlock = reinterpret_cast<void*>(reinterpret_cast<unsigned long long>(pArray) - 8);
    Element_1407E2890* pElement = pArray + nCount;
    for (; nCount; --nCount)
    {
        --pElement;
        pElement->~Element_1407E2890();
    }
    IAllocator* pAllocator = GetAllocator();
    if (pBlock)
        pAllocator->Free(pBlock);
    return (reinterpret_cast<void*>(reinterpret_cast<unsigned long long>(pArray) - 8));
}
