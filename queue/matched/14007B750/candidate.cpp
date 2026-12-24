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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A growable array with room for N elements inside it.
template <class T, int N> struct Inline_14007B750
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the storage is not owned
    char aLocal[N * sizeof(T)];             // 0x18

    Inline_14007B750() 
    {
        nSize = 0;
        pData = (T*)aLocal;
        nCapacity = N | 0x8000000000000000ull;
    }
    Inline_14007B750(Inline_14007B750&& o) : Inline_14007B750() { Assign(&o); }
    void Assign(Inline_14007B750* pOther);   // 0x000000014007BC20
};

struct Pair_14007B750 { unsigned long long n00; unsigned long long n08; };
typedef Inline_14007B750<Pair_14007B750, 128> Entry_14007B750;
void sub_000000014007C160(Entry_14007B750* pFirst, Entry_14007B750* pLast);   // 0x000000014007C160
// iblis: differs the same object seen through this vector element
Entry_14007B750* sub_000000014007C0A0(Entry_14007B750* pTo, const Entry_14007B750& tFrom);   // 0x000000014007C0A0

struct Vector_14007B750
{
    Entry_14007B750* pData;                         // 0x00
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
            Entry_14007B750* pNew = (Entry_14007B750*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14007B750), 0x10);
            Entry_14007B750* pOut = pNew;
            Entry_14007B750* pEnd = pData + nSize;
            for (Entry_14007B750* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14007B750(static_cast<Entry_14007B750&&>(*p));
            sub_000000014007C160(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_14007B750& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x000000014007B750
void Vector_14007B750::PushBack(const Entry_14007B750& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14007B750* pTo = pData + nSize;
    if (nIndex < nSize)
    {
        sub_000000014007C0A0(pTo, pData[nIndex]);
        ++nSize;
    }
    else
    {
        sub_000000014007C0A0(pTo, tValue);
        ++nSize;
    }
}
