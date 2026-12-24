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
    if (g_pAllocator) return g_pAllocator;
    g_DefaultAllocator.pVtbl = g_000000014169B820;
    g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    return g_pAllocator;
}

void sub_0000000140063C80(void* pObject);   // 0x0000000140063C80
// iblis: differs the stub definition takes no parameters; this caller passes the element

struct Element_140771770
{
    char aData[0x30];

    ~Element_140771770() { sub_0000000140063C80(this); }
};

// Destroys a counted array from its last element to its first and frees its block.
// 0x0000000140771770
void* sub_0000000140771770(Element_140771770* pArray)
{
    unsigned long long nCount = reinterpret_cast<unsigned long long*>(pArray)[-1];
    void* pBlock = reinterpret_cast<void*>(reinterpret_cast<unsigned long long>(pArray) - 8);
    Element_140771770* pElement = pArray + nCount;
    for (; nCount; --nCount)
    {
        --pElement;
        pElement->~Element_140771770();
    }
    IAllocator* pAllocator = GetAllocator();
    if (pBlock)
        pAllocator->Free(pBlock);
    return (reinterpret_cast<void*>(reinterpret_cast<unsigned long long>(pArray) - 8));
}
