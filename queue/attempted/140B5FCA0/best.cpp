// iblis: std:c++17
// 0x0000000140B5FCA0  resizes an allocator-backed array of 16-byte elements: grows the storage by half (at least to
// the new size and to 8), copies the old elements, and zero-fills the new ones.

#include <cstring>

struct Allocator_140B5FCA0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Element_140B5FCA0
{
    unsigned long long n0;
    unsigned long long n8;
};

struct Array_140B5FCA0
{
    Allocator_140B5FCA0* pAllocator;    // 0x00
    Element_140B5FCA0* pData;           // 0x08
    unsigned int nSize;                 // 0x10
    unsigned int nCapacity;             // 0x14

    void Resize(unsigned int nNewSize);
    __forceinline void Reallocate(unsigned int nNewCapacity)
    {
        Reallocate(nNewCapacity);
    }
};

// 0x0000000140B5FCA0
void Array_140B5FCA0::Resize(unsigned int nNewSize)
{
    if (nNewSize < nSize)
    {
        nSize = nNewSize;
        return;
    }
    if (nNewSize > nCapacity)
    {
        unsigned int nNewCapacity = nCapacity + nCapacity / 2;
        if (nNewSize > nNewCapacity)
            nNewCapacity = nNewSize;
        if (nNewCapacity < 8)
            nNewCapacity = 8;
        Reallocate(nNewCapacity);
    }
    for (unsigned int i = nSize; i < nNewSize; ++i)
        pData[i] = Element_140B5FCA0();
    nSize = nNewSize;
}
