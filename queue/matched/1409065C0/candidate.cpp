struct GlobalAllocator_1409065C0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_1409065C0
{
    void* p00;
    char aMember[0x128];                    // 0x08
};

struct Array_1409065C0
{
    Element_1409065C0* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
};

struct Container_1408F69D0
{
    ~Container_1408F69D0();   // 0x00000001408F69D0
};

// Destroys an array of 0x130-byte elements and frees its storage when the array owns it.
// 0x00000001409065C0
void sub_00000001409065C0(Array_1409065C0* pArray)
{
    Element_1409065C0* pEnd = pArray->pData + pArray->nCount;
    for (Element_1409065C0* p = pArray->pData; p != pEnd; ++p)
        ((Container_1408F69D0*)(p->aMember))->~Container_1408F69D0();
    if (pArray->nCapacity >= 0)
    {
        if (pArray->pData)
            reinterpret_cast<GlobalAllocator_1409065C0*>(&g_0000000141C1DCD0)->Free(pArray->pData);
        pArray->pData = nullptr;
    }
}
