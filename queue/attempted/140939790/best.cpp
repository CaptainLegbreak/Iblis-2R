// iblis: std:c++17
// Move constructor of an array with room for four 16-byte elements of its own: takes over owned storage and
// leaves the source empty; elements in storage the source does not own (top bit of the capacity word) are moved
// one by one, into new storage when there are more than four.

#include <new>

struct IAllocator_140939790
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_140939790* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Handle_140939790
{
    void* p;                                    // 0x00

    Handle_140939790(Handle_140939790&& other) : p(other.p) { other.p = nullptr; }
};

struct Entry_140939790
{
    int nKey;                                   // 0x00
    Handle_140939790 tValue;                    // 0x08

    Entry_140939790(Entry_140939790&& other) : nKey(other.nKey), tValue(static_cast<Handle_140939790&&>(other.tValue)) {}
};

template <class T>
inline T* MoveRange(T* pFirst, T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) T(static_cast<T&&>(*pFirst));
    return pDest;
}

struct Array_140939790
{
    Entry_140939790* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacityWord;           // 0x10  top bit: storage is not owned
    unsigned char aBuffer[4 * sizeof(Entry_140939790)];   // 0x18

    void Assign(Entry_140939790* pBegin, Entry_140939790* pEnd)
    {
        unsigned long long nCount = pEnd - pBegin;
        Entry_140939790* pOut = reinterpret_cast<Entry_140939790*>(aBuffer);
        if (nCount > 4)
        {
            pOut = static_cast<Entry_140939790*>(sub_0000000140B3AC60()->Allocate(nCount * sizeof(Entry_140939790), 16));
            pData = pOut;
            nCapacityWord = (nCapacityWord & 0x8000000000000000ull) | (nCount & 0x7FFFFFFFFFFFFFFFull);
            nCapacityWord &= 0x7FFFFFFFFFFFFFFFull;
        }
        MoveRange(pBegin, pEnd, pOut);
        nSize = nCount;
    }
    Array_140939790(Array_140939790&& other);
};

// 0x0000000140939790
Array_140939790::Array_140939790(Array_140939790&& other)
    : pData(reinterpret_cast<Entry_140939790*>(aBuffer)), nSize(0), nCapacityWord(0x8000000000000004ull)
{
    Entry_140939790* pBegin = other.pData;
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
        Assign(pBegin, pBegin + other.nSize);
    }
}
