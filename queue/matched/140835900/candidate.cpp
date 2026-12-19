struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

void sub_000000014090D6F0(void* pMember);   // 0x000000014090D6F0
// iblis: differs takes the member it releases in rcx; the starter stubs elsewhere declare it with no parameters

struct Element_140835900
{
    char unk0x00[0x18];
    void* pValue;           // 0x18

    ~Element_140835900()
    {
        if (pValue)
            sub_000000014090D6F0(pValue);
    }
};

struct Allocator_140835900
{
    void deallocate(Element_140835900* pMemory, unsigned long long nCount)
    {
        if (pMemory)
            sub_00000001406DC3E0()->Free(pMemory);
    }
};

inline void DestroyRange_140835900(Element_140835900* pFirst, Element_140835900* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140835900();
}

struct Vector_140835900
{
    Element_140835900* pBegin;      // 0x00
    Element_140835900* pEnd;        // 0x08
    Element_140835900* pCapacity;   // 0x10

    void ChangeArray(Element_140835900* pNew, unsigned long long nSize, unsigned long long nCapacity);
};

// Replaces a vector's storage of 0x20-byte elements: destroys the old elements (each releases the member at +0x18),
// frees the old block and takes the new one with its size and capacity (the standard vector's _Change_array).
// 0x0000000140835900
void Vector_140835900::ChangeArray(Element_140835900* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140835900*& pFirst = pBegin;
    Element_140835900*& pLast = pEnd;
    Element_140835900*& pLimit = pCapacity;
    if (pFirst)
    {
        DestroyRange_140835900(pFirst, pLast);
        Allocator_140835900().deallocate(pFirst, static_cast<unsigned long long>(pLimit - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pLimit = pNew + nCapacity;
}
