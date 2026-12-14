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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Element_1407E2920 { char data[0x18]; };
void sub_000000014005F410(Element_1407E2920* pElement);   // 0x000000014005F410
// iblis: differs the element destructor takes the element in rcx

// Destroys an array made by new[] (count stored 8 bytes before it) back to front and frees the block.
// 0x00000001407E2920
void* sub_00000001407E2920(Element_1407E2920* pArray)
{
    void* pBlock = (char*)pArray - 8;
    unsigned long long nCount = ((unsigned long long*)pArray)[-1];
    Element_1407E2920* pElement = pArray + nCount;
    while (nCount)
    {
        --pElement;
        sub_000000014005F410(pElement);
        --nCount;
    }
    IAllocator* pAllocator = GetAllocator();
    if (pBlock)
        pAllocator->Free(pBlock);
    return pBlock;
}
