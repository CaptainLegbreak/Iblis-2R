struct GlobalAllocator_140978F90
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Element_140978F90
{
    void* p00;
    char aMember[0x128];                    // 0x08
};

struct Array_140978F90
{
    Element_140978F90* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
};

struct Container_1409696A0
{
    ~Container_1409696A0();   // 0x00000001409696A0
};

// Destroys an array of 0x130-byte elements and frees its storage when the array owns it.
// 0x0000000140978F90
void sub_0000000140978F90(Array_140978F90* pArray)
{
    Element_140978F90* pEnd = pArray->pData + pArray->nCount;
    for (Element_140978F90* p = pArray->pData; p != pEnd; ++p)
        ((Container_1409696A0*)(p->aMember))->~Container_1409696A0();
    if (pArray->nCapacity >= 0)
    {
        if (pArray->pData)
            reinterpret_cast<GlobalAllocator_140978F90*>(&g_0000000141D0CEA0)->Free(pArray->pData);
        pArray->pData = nullptr;
    }
}
