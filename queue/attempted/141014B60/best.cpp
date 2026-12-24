// Builds a sorted array from a plain one: copies the values and, when they aren't in order, bubble-sorts them.
[[nodiscard]] inline void* __cdecl operator new(unsigned long long nSize, void* pWhere) noexcept { (void)nSize; return pWhere; }

struct SmallArray_141014D30
{
    struct Heap
    {
        unsigned int* pElements;            // 0x08
        unsigned int nCapacity;             // 0x10
    };

    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Heap tHeap;                         // 0x08
        unsigned char aInline[6 * 4 + 3];
    };

    __forceinline unsigned int* Inline() { return (unsigned int*)(((unsigned long long)aInline + 3) & ~3ull); }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline unsigned int* begin() { return Elements(); }
    __forceinline unsigned int* end() { return Elements() + Count(); }
    __forceinline unsigned int& operator[](unsigned int n) { return Elements()[n]; }
    __forceinline void Set(unsigned int n, unsigned int nValue) { Elements()[n] = nValue; }
    __forceinline unsigned int Capacity() const { return (nCountAndFlag & 0x80000000) ? tHeap.nCapacity : 6; }
    __forceinline unsigned int* Elements() { return (nCountAndFlag & 0x80000000) ? tHeap.pElements : Inline(); }

    bool sub_0000000141014D30(unsigned int nNew);   // 0x0000000141014D30

    __forceinline bool Reserve(unsigned int nNeeded)
    {
        if (nNeeded > Capacity())
        {
            unsigned int nNew = nNeeded + 8 + (nNeeded >> 1);
            if (nNew < nNeeded || !sub_0000000141014D30(nNew))
                return false;
        }
        return true;
    }
    __forceinline bool SetCount(unsigned int nNew)
    {
        if (!Reserve(nNew))
            return false;
        unsigned int* pElements = Elements();
        for (long long i = (int)(0 - nNew); i < 0; ++i)
        {
            unsigned int* p = &pElements[nNew + i];
            if (p)
                *p = 0;
        }
        nCountAndFlag &= 0x80000000;
        nCountAndFlag |= nNew;
        return true;
    }
};

struct Array_141014B60
{
    const unsigned int* pData;              // 0x00
    unsigned int nCount;                    // 0x08
};

__forceinline void Sort_141014B60(unsigned int* pBegin, unsigned int* pEnd)
{
    unsigned int n = (unsigned int)(pEnd - pBegin);
    do
    {
        unsigned int nLast = 0;
        for (unsigned int i = 1; i < n; ++i)
        {
            unsigned int* p = pBegin + i;
            if (*p < p[-1])
            {
                unsigned int nValue = *p;
                *p = pBegin[i - 1];
                pBegin[i - 1] = nValue;
                nLast = i;
            }
        }
        n = nLast;
    } while (n);
}

struct SortedArray_141014B60 : SmallArray_141014D30
{
    SortedArray_141014B60(const Array_141014B60& tFrom);
};

// 0x0000000141014B60
SortedArray_141014B60::SortedArray_141014B60(const Array_141014B60& tFrom)
{
    nCountAndFlag = 0;
    if (tFrom.pData && tFrom.nCount)
    {
        SetCount(tFrom.nCount);
        bool bUnsorted = false;
        Set(0, tFrom.pData[0]);
        for (unsigned int i = 1; i < tFrom.nCount; ++i)
        {
            Set(i, tFrom.pData[i]);
            if (tFrom.pData[i - 1] > tFrom.pData[i])
                bUnsorted = true;
        }
        if (bUnsorted)
            Sort_141014B60(begin(), end());
    }
}
