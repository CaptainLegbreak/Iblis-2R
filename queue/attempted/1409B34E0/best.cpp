struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Range_1409B34E0
{
    void* const* pData;                 // 0x00
    unsigned long long nCount;          // 0x08

    void* const* begin() const { return pData; }
    void* const* end() const { return pData + nCount; }
};

inline void** CopyRange_1409B34E0(void* const* pBegin, void* const* pEnd, void** pOut)
{
    for (; pBegin != pEnd; ++pBegin, ++pOut)
        *pOut = *pBegin;
    return pOut;
}

// An array with room for 16 pointers inside it; the capacity's high bit marks the inline storage.
struct SmallArray_1409B34E0
{
    void** pData;                       // 0x00
    unsigned long long nCount;          // 0x08
    unsigned long long nCapacity;       // 0x10
    void* aInline[16];                  // 0x18

    SmallArray_1409B34E0(const Range_1409B34E0& tRange);
};

// 0x00000001409B34E0
SmallArray_1409B34E0::SmallArray_1409B34E0(const Range_1409B34E0& tRange)
    : pData(aInline), nCount(0), nCapacity(0x8000000000000010)
{
    void* const* pBegin = tRange.begin();
    void* const* pEnd = tRange.end();
    unsigned long long n = pEnd - pBegin;
    if (n)
    {
        if (n > 16)
        {
            pData = static_cast<void**>(sub_0000000140BB4BD0()->Alloc(n * sizeof(void*), 8));
            nCapacity = n & 0x7fffffffffffffff;
        }
        void** pOut = pData;
        for (; pBegin != pEnd; ++pBegin, ++pOut)
            *pOut = *pBegin;
        nCount = n;
    }
}
