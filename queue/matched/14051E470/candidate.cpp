struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_14051E470
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
    __forceinline ~Array_14051E470() noexcept
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct OwnedArray_14051E470
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
    __forceinline ~OwnedArray_14051E470() noexcept
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Element_14051E470
{
    Array_14051E470 tFirst;         // 0x00
    char _unk0x18[0x40];
    OwnedArray_14051E470 tSecond;   // 0x58
};

// Destroys the elements in [pFirst, pLast): each frees its second array (clearing it) and then its first.
// 0x000000014051E470
void sub_000000014051E470(Element_14051E470* pFirst, Element_14051E470* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_14051E470();
}
