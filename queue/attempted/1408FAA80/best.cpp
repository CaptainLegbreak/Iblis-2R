struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// An array of ints whose capacity word keeps a "storage not owned" flag in its top bit.
struct IntArray_1408FAA80
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        long long nRaw;                     // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };

    IntArray_1408FAA80& operator=(IntArray_1408FAA80&& tOther);

    void AssignRange(const int* pBegin, const int* pEnd)
    {
        nSize = 0;
        unsigned long long nCount = pEnd - pBegin;
        if (nCount > nCapacity || nRaw >= 0)
        {
            pData = (int*)sub_0000000140BB4BD0()->Allocate(nCount * 4, 4);
            nRaw = nCount & 0x7FFFFFFFFFFFFFFFull;
        }
        int* pOut = pData;
        for (; pBegin != pEnd; ++pBegin, ++pOut)
            *pOut = *pBegin;
        nSize = nCount;
    }
};

// Move assignment: frees its own storage, then takes the other array's storage when the other owns it, or copies
// the other's elements (into its own storage when that is borrowed and big enough).
// 0x00000001408FAA80
IntArray_1408FAA80& IntArray_1408FAA80::operator=(IntArray_1408FAA80&& tOther)
{
    if (this != &tOther)
    {
        if (nRaw >= 0)
        {
            int* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = nullptr;
        if (tOther.nRaw >= 0)
        {
            bNotOwned = 0;
            pData = tOther.pData;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.nCapacity = 0;
            tOther.pData = nullptr;
            tOther.nSize = 0;
        }
        else
        {
            AssignRange(tOther.pData, tOther.pData + tOther.nSize);
        }
    }
    return *this;
}
