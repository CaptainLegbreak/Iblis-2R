// iblis: std:c++17
#include <atomic>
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

// A growable array with room for N elements inside it.
template <class T, int N> struct Inline_14008A7F0
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the storage is not owned
    char aLocal[N * sizeof(T)];             // 0x18

    Inline_14008A7F0() 
    {
        nSize = 0;
        pData = (T*)aLocal;
        nCapacity = N | 0x8000000000000000ull;
    }
    Inline_14008A7F0(Inline_14008A7F0&& o) : Inline_14008A7F0() { Assign(&o); }
    void Assign(Inline_14008A7F0* pOther);   // 0x000000014008ACC0
};

struct Pair_14008A7F0 { unsigned long long n00; unsigned long long n08; };
typedef Inline_14008A7F0<Pair_14008A7F0, 128> Entry_14008A7F0;
void sub_000000014008B200(Entry_14008A7F0* pFirst, Entry_14008A7F0* pLast);   // 0x000000014008B200
// iblis: differs the same object seen through this vector element
Entry_14008A7F0* sub_000000014008B140(Entry_14008A7F0* pTo, const Entry_14008A7F0& tFrom);   // 0x000000014008B140

struct Vector_14008A7F0
{
    Entry_14008A7F0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_14008A7F0* pNew = (Entry_14008A7F0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_14008A7F0), 0x10);
            Entry_14008A7F0* pOut = pNew;
            Entry_14008A7F0* pEnd = pData + nSize;
            for (Entry_14008A7F0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14008A7F0(static_cast<Entry_14008A7F0&&>(*p));
            sub_000000014008B200(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_14008A7F0& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x000000014008A7F0
void Vector_14008A7F0::PushBack(const Entry_14008A7F0& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14008A7F0* pTo = pData + nSize;
    if (nIndex < nSize)
    {
        sub_000000014008B140(pTo, pData[nIndex]);
        ++nSize;
    }
    else
    {
        sub_000000014008B140(pTo, tValue);
        ++nSize;
    }
}
