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
template <class T, int N> struct Inline_140256A60
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the storage is not owned
    char aLocal[N * sizeof(T)];             // 0x18

    Inline_140256A60() 
    {
        nSize = 0;
        pData = (T*)aLocal;
        nCapacity = N | 0x8000000000000000ull;
    }
    Inline_140256A60(const Inline_140256A60& o) : Inline_140256A60() { Assign(&o); }
    void Assign(const Inline_140256A60* pOther);   // 0x00000001401EBDB0
};

struct sub_0000000140256FB0_Element
{
    int n00;                                // 0x00
    Inline_140256A60<unsigned long long, 16> t08;   // 0x08

    sub_0000000140256FB0_Element(const sub_0000000140256FB0_Element& o) : n00(o.n00), t08(o.t08) {}
};
void sub_0000000140256FB0(sub_0000000140256FB0_Element* pFirst, sub_0000000140256FB0_Element* pLast);   // 0x0000000140256FB0

struct Vector_140256A60
{
    sub_0000000140256FB0_Element* pData;    // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Free()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
    // Room for nCount elements in memory of its own.
    void Allocate(unsigned long long nCount)
    {
        if (nCount > nCapacity || !bNotOwned)
        {
            pData = (sub_0000000140256FB0_Element*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(sub_0000000140256FB0_Element), 0x10);
            nCapacity = nCount;
            bNotOwned = 0;
        }
    }
    void Assign(const sub_0000000140256FB0_Element* pFirst, const sub_0000000140256FB0_Element* pLast)
    {
        const unsigned long long nCount = pLast - pFirst;
        Allocate(nCount);
        sub_0000000140256FB0_Element* pOut = pData;
        for (const sub_0000000140256FB0_Element* p = pFirst; p != pLast; ++p, ++pOut)
            new (pOut) sub_0000000140256FB0_Element(*p);
        nSize = nCount;
    }
    Vector_140256A60& operator=(Vector_140256A60&& tOther);
};

// Takes the elements over from another array: its memory where the other owns it, and a copy of them where it doesn't.
// 0x0000000140256A60
Vector_140256A60& Vector_140256A60::operator=(Vector_140256A60&& tOther)
{
    if (this != &tOther)
    {
        sub_0000000140256FB0(pData, pData + nSize);
        Free();
        if (!tOther.bNotOwned)
        {
            bNotOwned = 0;
            pData = tOther.pData;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.nCapacity = 0;
            tOther.pData = nullptr;
            tOther.nSize = 0;
        }
        else
        {
            nSize = 0;
            Assign(tOther.pData, tOther.pData + tOther.nSize);
        }
    }
    return *this;
}
