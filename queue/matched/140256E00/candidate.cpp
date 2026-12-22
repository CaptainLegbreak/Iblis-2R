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
template <class T, int N> struct Inline_140256E00
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the storage is not owned
    char aLocal[N * sizeof(T)];             // 0x18

    Inline_140256E00() 
    {
        nSize = 0;
        pData = (T*)aLocal;
        nCapacity = N | 0x8000000000000000ull;
    }
    Inline_140256E00(const Inline_140256E00& o) : Inline_140256E00() { Assign(&o); }
    void Assign(const Inline_140256E00* pOther);   // 0x00000001401EBDB0
};

struct sub_0000000140256FB0_Element
{
    int n00;                                // 0x00
    Inline_140256E00<unsigned long long, 16> t08;   // 0x08

    sub_0000000140256FB0_Element(const sub_0000000140256FB0_Element& o) : n00(o.n00), t08(o.t08) {}
};
void sub_0000000140256FB0(sub_0000000140256FB0_Element* pFirst, sub_0000000140256FB0_Element* pLast);   // 0x0000000140256FB0

struct Vector_140256E00
{
    sub_0000000140256FB0_Element* pData;                         // 0x00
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
            sub_0000000140256FB0_Element* pNew = (sub_0000000140256FB0_Element*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(sub_0000000140256FB0_Element), 0x10);
            sub_0000000140256FB0_Element* pOut = pNew;
            sub_0000000140256FB0_Element* pEnd = pData + nSize;
            for (sub_0000000140256FB0_Element* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) sub_0000000140256FB0_Element(static_cast<sub_0000000140256FB0_Element&&>(*p));
            sub_0000000140256FB0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    sub_0000000140256FB0_Element& EmplaceBack(const sub_0000000140256FB0_Element& tValue);
};

// Appends an element and returns it.
// 0x0000000140256E00
sub_0000000140256FB0_Element& Vector_140256E00::EmplaceBack(const sub_0000000140256FB0_Element& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    sub_0000000140256FB0_Element* pTo = pData + nSize;
    new (pTo) sub_0000000140256FB0_Element(tValue);
    ++nSize;
    return *pTo;
}
