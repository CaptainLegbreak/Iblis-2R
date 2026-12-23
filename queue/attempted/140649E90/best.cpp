// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Pair_140649E90
{
    float fFirst;
    float fSecond;
};

template <class T>
inline T* CopyRange(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) T(*pFirst);
    return pDest;
}
struct Array_140649E90
{
    Pair_140649E90* pData;                         // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacityBits;              // 0x10: capacity, top bit set when the storage is borrowed

    Pair_140649E90* begin() { return pData; }
    unsigned long long Capacity() const { return nCapacityBits & 0x7FFFFFFFFFFFFFFF; }
    bool IsOwned() const { return (long long)nCapacityBits >= 0; }
    bool NeedsStorage(unsigned long long n) const { const unsigned long long nBits = nCapacityBits; return n > (nBits & 0x7FFFFFFFFFFFFFFF) || (long long)nBits >= 0; }

    void Assign(const Pair_140649E90* pFirst, const Pair_140649E90* pLast)
    {
        const unsigned long long n = pLast - pFirst;
        if (IsOwned() || n > Capacity())
        {
            pData = (Pair_140649E90*)sub_0000000140BB4BD0()->Allocate(n * sizeof(Pair_140649E90), 16);
            nCapacityBits = n & 0x7FFFFFFFFFFFFFFF;
        }
            CopyRange(pFirst, pLast, pData);
        nCount = n;
    }

    Array_140649E90& operator=(Array_140649E90&& tOther)
    {
        if (this != &tOther)
        {
            if (IsOwned())
            {
            Pair_140649E90* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
                pData = nullptr;
            }
            if (tOther.IsOwned())
            {
                nCapacityBits &= 0x7FFFFFFFFFFFFFFF;
                pData = tOther.pData;
                nCount = tOther.nCount;
                nCapacityBits = tOther.nCapacityBits & 0x7FFFFFFFFFFFFFFF;
                tOther.nCapacityBits &= 0x8000000000000000;
                tOther.pData = nullptr;
                tOther.nCount = 0;
            }
            else
            {
                nCount = 0;
                Assign(tOther.pData, tOther.pData + tOther.nCount);
            }
        }
        return *this;
    }
};

struct Record_140649E90
{
    Pair_140649E90 tPair00;                 // 0x00
    int n08;                                // 0x08
    Pair_140649E90 tPair0C;                 // 0x0C
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    short n34;                              // 0x34
    short n36;                              // 0x36
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    Array_140649E90 tPairs;                 // 0x40

    Record_140649E90& sub_0000000140649E90(Record_140649E90&& tOther);
};

// The record's move assignment: copies the plain fields and moves the pair array.
// 0x0000000140649E90
Record_140649E90& Record_140649E90::sub_0000000140649E90(Record_140649E90&& tOther)
{
    tPair00 = tOther.tPair00;
    n08 = tOther.n08;
    tPair0C = tOther.tPair0C;
    n14 = tOther.n14;
    n18 = tOther.n18;
    n1C = tOther.n1C;
    n20 = tOther.n20;
    n24 = tOther.n24;
    n28 = tOther.n28;
    n2C = tOther.n2C;
    n30 = tOther.n30;
    n34 = tOther.n34;
    n36 = tOther.n36;
    n38 = tOther.n38;
    n3C = tOther.n3C;
    tPairs = static_cast<Array_140649E90&&>(tOther.tPairs);
    return *this;
}
