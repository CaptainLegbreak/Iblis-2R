struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A 0x50-byte polymorphic element.
struct Element_14110C160
{
    virtual ~Element_14110C160();
    char aData[0x48];
};

struct Array_14110C160
{
    Element_14110C160* pData;           // 0x00
    long long nCount;                   // 0x08
    long long nCapacity;                // 0x10, negative when the storage is not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x000000014110C160
void sub_000000014110C160(Array_14110C160* pArray)
{
    Element_14110C160* p = pArray->pData;
    Element_14110C160* pEnd = p + pArray->nCount;
    for (; p != pEnd; ++p)
        p->~Element_14110C160();
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = 0;
    }
}
