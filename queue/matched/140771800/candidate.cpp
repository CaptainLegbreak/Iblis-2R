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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Element_140771800 { char data[0x18]; };
void sub_0000000140063C80(Element_140771800* pElement);   // 0x0000000140063C80
// iblis: differs the element destructor takes the element in rcx

// Destroys an array made by new[] (count stored 8 bytes before it) back to front and frees the block.
// 0x0000000140771800
void* sub_0000000140771800(Element_140771800* pArray)
{
    void* pBlock = (char*)pArray - 8;
    unsigned long long nCount = ((unsigned long long*)pArray)[-1];
    Element_140771800* pElement = pArray + nCount;
    while (nCount)
    {
        --pElement;
        --nCount;
        sub_0000000140063C80(pElement);
    }
    IAllocator* pAllocator = GetAllocator();
    if (pBlock)
        pAllocator->Free(pBlock);
    return ((char*)pArray - 8);
}
