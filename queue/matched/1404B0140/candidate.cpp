struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1404B0140
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
    __forceinline ~Array_1404B0140() noexcept
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct OwnedArray_1404B0140
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
    __forceinline ~OwnedArray_1404B0140() noexcept
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Element_1404B0140
{
    Array_1404B0140 tFirst;         // 0x00
    char _unk0x18[0x40];
    OwnedArray_1404B0140 tSecond;   // 0x58
};

// Destroys the elements in [pFirst, pLast): each frees its second array (clearing it) and then its first.
// 0x00000001404B0140
void sub_00000001404B0140(Element_1404B0140* pFirst, Element_1404B0140* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_1404B0140();
}
