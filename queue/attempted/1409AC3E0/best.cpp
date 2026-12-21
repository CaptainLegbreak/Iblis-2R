// Move constructor of an array with room for four 16-byte elements of its own: takes over owned storage and
// leaves the source empty; elements in storage the source does not own (top bit of the capacity word) are moved
// one by one, into new storage when there are more than four.

struct IAllocator_1409AC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1409AC3E0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in the array units

struct Entry_1409AC3E0
{
    int nKey;                                   // 0x00
    void* pValue;                               // 0x08

    Entry_1409AC3E0(Entry_1409AC3E0&& other) : nKey(other.nKey), pValue(other.pValue) { other.pValue = nullptr; }
};

struct Array_1409AC3E0
{
    Entry_1409AC3E0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacityWord;           // 0x10  top bit: storage is not owned
    unsigned char aBuffer[4 * sizeof(Entry_1409AC3E0)];   // 0x18

    Array_1409AC3E0(Array_1409AC3E0&& other);
};

// 0x00000001409AC3E0
Array_1409AC3E0::Array_1409AC3E0(Array_1409AC3E0&& other)
    : pData(reinterpret_cast<Entry_1409AC3E0*>(aBuffer)), nSize(0), nCapacityWord(0x8000000000000004ull)
{
    Entry_1409AC3E0* pBegin = other.pData;
    if ((long long)other.nCapacityWord >= 0)
    {
        nCapacityWord &= 0x7FFFFFFFFFFFFFFFull;
        pData = pBegin;
        nSize = other.nSize;
        nCapacityWord = (nCapacityWord & 0x8000000000000000ull) | (other.nCapacityWord & 0x7FFFFFFFFFFFFFFFull);
        other.nCapacityWord &= 0x8000000000000000ull;
        other.pData = nullptr;
        other.nSize = 0;
    }
    else
    {
        Entry_1409AC3E0* pEnd = pBegin + other.nSize;
        unsigned long long nCount = pEnd - pBegin;
        Entry_1409AC3E0* pOut = reinterpret_cast<Entry_1409AC3E0*>(aBuffer);
        if (nCount > 4)
        {
            pOut = static_cast<Entry_1409AC3E0*>(sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Entry_1409AC3E0), 16));
            pData = pOut;
            nCapacityWord = (nCapacityWord & 0x8000000000000000ull) | (nCount & 0x7FFFFFFFFFFFFFFFull);
            nCapacityWord &= 0x7FFFFFFFFFFFFFFFull;
        }
        for (Entry_1409AC3E0* pIn = pBegin; pIn != pEnd; ++pIn, ++pOut)
        {
            pOut->nKey = pIn->nKey;
            pOut->pValue = pIn->pValue;
            pIn->pValue = nullptr;
        }
        nSize = nCount;
    }
}
