// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_1405619D0 { int n00, n04, n08; float n0C; unsigned long long q10; __forceinline Entry_1405619D0(const Entry_1405619D0& o) : n00(o.n00), n04(o.n04), n08(o.n08), n0C(o.n0C), q10(o.q10) {} };

template <class T> __forceinline T* Copy1(const T* pFirst, const T* pLast, T* pOut) { for (; pFirst != pLast; ++pFirst, ++pOut) new (pOut) T(*pFirst); return pOut; }
template <class T> __forceinline void Copy2(T* pOut, const T* pFirst, const T* pLast) { while (pFirst != pLast) { new (pOut) T(*pFirst); ++pOut; ++pFirst; } }
template <class T> __forceinline T* Copy3(T* pFirst, T* pLast, T* pOut) { for (; pFirst != pLast; ++pOut, ++pFirst) new (pOut) T(*pFirst); return pOut; }
// A vector with room for four entries inside it.
struct Vector_1405619D0
{
    Entry_1405619D0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    char aInline[4 * sizeof(Entry_1405619D0)];   // 0x18

    __forceinline Entry_1405619D0* begin() const { return pData; }
    __forceinline Entry_1405619D0* end() const { return pData + nSize; }
    __forceinline Vector_1405619D0(const Vector_1405619D0& tOther)
    {
        nSize = 0;
        *(unsigned long long*)((char*)this + 0x10) = 4 | (1ull << 63);
        pData = (Entry_1405619D0*)aInline;
        Append(tOther.begin(), tOther.end());
    }
    __forceinline void Append(const Entry_1405619D0* pFirst, const Entry_1405619D0* pLast)
    {
        unsigned long long nCount = pLast - pFirst;
        if (!nCount)
            return;
        if (nCount > nCapacity)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pData = (Entry_1405619D0*)pAllocator->Alloc(nCount * sizeof(Entry_1405619D0), 0x10);
            nCapacity = nCount;
            bInline = 0;
        }
        Copy1(pFirst, pLast, pData);
        nSize = nCount;
    }
};

struct Record_1405619D0
{
    Vector_1405619D0 tEntries;              // 0x00
    int n78;                                // 0x78
    int n7C;                                // 0x7C
    int n80;                                // 0x80
    int n84;                                // 0x84
};

// Copies the record into the memory given.
// 0x00000001405619D0
Record_1405619D0* sub_00000001405619D0(Record_1405619D0* pTo, const Record_1405619D0& tFrom)
{
    return new (pTo) Record_1405619D0(tFrom);
}
