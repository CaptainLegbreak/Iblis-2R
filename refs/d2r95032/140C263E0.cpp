// The allocator the buffers come from.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer that owns its memory unless its capacity is negative.
struct Buffer_14005CC30
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    void FreeData()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

// An element: three owned buffers and an entry array.
struct Element_140C263E0
{
    Buffer_14005CC30 tFirst;            // 0x00
    char aUnknown18[0x10];              // 0x18
    Buffer_14005CC30 tSecond;           // 0x28
    char aUnknown40[0x10];              // 0x40
    char aEntries[0x18];                // 0x50
    char aUnknown68[0x08];              // 0x68
    Buffer_14005CC30 tThird;            // 0x70
    char aUnknown88[0x10];              // 0x88

    void Destroy()
    {
        tThird.FreeData();
        sub_000000014005CC30((Array_14005CC30*)aEntries);
        tSecond.FreeData();
        tFirst.FreeData();
    }
};

struct Array_140C263E0
{
    Element_140C263E0* pElements;       // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};

// Destroys every element, then frees the array's own buffer when it owns one and drops the pointer to it.
// 0x0000000140C263E0
void sub_0000000140C263E0(Array_140C263E0* pArray)
{
    for (Element_140C263E0* pElement = pArray->pElements, *pEnd = pElement + pArray->nCount; pElement != pEnd; ++pElement)
        pElement->Destroy();
    if (pArray->nCapacity >= 0)
    {
        void* p = pArray->pElements;
        sub_0000000140BB4BD0()->Free(p);
        pArray->pElements = 0;
    }
}
