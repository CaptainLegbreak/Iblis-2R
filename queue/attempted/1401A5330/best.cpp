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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Elem_1401A5330
{
    void* p00;
    void* p08;
};

void sub_0000000140663EA0(Elem_1401A5330* pElem);   // 0x0000000140663EA0

// Destroys a counted array (count stored just before it) from the last element down, frees its block and returns it.
// 0x00000001401A5330
void* sub_00000001401A5330(Elem_1401A5330* pArray)
{
    unsigned long long nCount = reinterpret_cast<unsigned long long*>(pArray)[-1];
    Elem_1401A5330* pElem = pArray + nCount;
    while (nCount--)
        sub_0000000140663EA0(--pElem);
    void* pBlock = reinterpret_cast<char*>(pArray) - 8;
    IAllocator* pAllocator = GetAllocator();
    if (pBlock)
        pAllocator->Free(pBlock);
    return pBlock;
}
