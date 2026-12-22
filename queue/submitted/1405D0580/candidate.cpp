// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_1405D0580 { int n00, n04, n08; float n0C; unsigned long long q10; __forceinline Entry_1405D0580(const Entry_1405D0580& o) : n00(o.n00), n04(o.n04), n08(o.n08), n0C(o.n0C), q10(o.q10) {} };

template <class T> __forceinline T* Copy1(const T* pFirst, const T* pLast, T* pOut) { for (; pFirst != pLast; ++pFirst, ++pOut) new (pOut) T(*pFirst); return pOut; }
template <class T> __forceinline void Copy2(T* pOut, const T* pFirst, const T* pLast) { while (pFirst != pLast) { new (pOut) T(*pFirst); ++pOut; ++pFirst; } }
template <class T> __forceinline T* Copy3(T* pFirst, T* pLast, T* pOut) { for (; pFirst != pLast; ++pOut, ++pFirst) new (pOut) T(*pFirst); return pOut; }
// A vector with room for four entries inside it.
struct Vector_1405D0580
{
    Entry_1405D0580* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    char aInline[4 * sizeof(Entry_1405D0580)];   // 0x18

    __forceinline Entry_1405D0580* begin() const { return pData; }
    __forceinline Entry_1405D0580* end() const { return pData + nSize; }
    __forceinline Vector_1405D0580(const Vector_1405D0580& tOther)
    {
        nSize = 0;
        *(unsigned long long*)((char*)this + 0x10) = 4 | (1ull << 63);
        pData = (Entry_1405D0580*)aInline;
        Append(tOther.begin(), tOther.end());
    }
    __forceinline void Append(const Entry_1405D0580* pFirst, const Entry_1405D0580* pLast)
    {
        unsigned long long nCount = pLast - pFirst;
        if (!nCount)
            return;
        if (nCount > nCapacity)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pData = (Entry_1405D0580*)pAllocator->Alloc(nCount * sizeof(Entry_1405D0580), 0x10);
            nCapacity = nCount;
            bInline = 0;
        }
        Copy1(pFirst, pLast, pData);
        nSize = nCount;
    }
};

struct Record_1405D0580
{
    Vector_1405D0580 tEntries;              // 0x00
    int n78;                                // 0x78
    int n7C;                                // 0x7C
    int n80;                                // 0x80
    int n84;                                // 0x84
};

// Copies the record into the memory given.
// 0x00000001405D0580
Record_1405D0580* sub_00000001405D0580(Record_1405D0580* pTo, const Record_1405D0580& tFrom)
{
    return new (pTo) Record_1405D0580(tFrom);
}
