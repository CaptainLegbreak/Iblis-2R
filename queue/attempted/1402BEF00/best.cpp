// iblis: std:c++17
#include <new>
// Move constructor of an array of parsed treasure class rows: takes the storage over when the other array owns it, else copies the rows.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Row{char name[48];int picks;short group,level,quality[6];int noDrop;char items[10][64];int probability[10];short firstSeason,lastSeason;int questFlag,questFlagEx,condition;unsigned char noAlwaysSpawn;};
static_assert(sizeof(Row)==772,"actual current parsed row extent");
template <class T>
inline T* CopyRange(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        new (pDest) T(*pFirst);
    return pDest;
}
struct Array
{
    Row* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacityWord;       // 0x10: the top bit marks storage the array does not own

    const Row* begin() const { return pData; }
    const Row* end() const { return pData + nSize; }
    void Assign(const Row* pFirst, const Row* pLast)
    {
        const unsigned long long n = pLast - pFirst;
        pData = (Row*)sub_0000000140BB4BD0()->Allocate(n * sizeof(Row), 16);
        nCapacityWord = n & 0x7FFFFFFFFFFFFFFFull;
        CopyRange(pFirst, pLast, pData);
        nSize = n;
    }
    Array(Array&& tOther);
};

// 0x00000001402BEF00
Array::Array(Array&& tOther) : pData(nullptr), nSize(0), nCapacityWord(0)
{
    if ((long long)tOther.nCapacityWord >= 0)
    {
        pData = tOther.pData;
        nSize = tOther.nSize;
        nCapacityWord = tOther.nCapacityWord & 0x7FFFFFFFFFFFFFFFull;
        tOther.nCapacityWord &= 0x8000000000000000ull;
        tOther.pData = nullptr;
        tOther.nSize = 0;
        return;
    }
    Assign(tOther.pData, tOther.pData + tOther.nSize);
}
