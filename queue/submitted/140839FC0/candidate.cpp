typedef unsigned long long size_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

// A 0xC8-byte element whose first member is a buffer it owns unless its capacity is negative.
struct Element_140839FC0
{
    void* pData;                        // 0x00
    size_t nSize;                       // 0x08
    long long nCapacity;                // 0x10
    char pad18[0xB0];

    ~Element_140839FC0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

inline void DestroyRange_140839FC0(Element_140839FC0* pFirst, Element_140839FC0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140839FC0();
}

inline void Deallocate_140839FC0(Element_140839FC0* p)
{
    if (p)
        sub_00000001406DC3E0()->Free(p);
}

struct Vector_140839FC0
{
    Element_140839FC0* pFirst;          // 0x00
    Element_140839FC0* pLast;           // 0x08
    Element_140839FC0* pEnd;            // 0x10
};

// std::vector::_Change_array: destroys and frees the old elements, then takes over the new array.
// 0x0000000140839FC0
// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x0000000140839FC0
void sub_0000000140839FC0(Vector_140839FC0* pVector, Element_140839FC0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140839FC0*& rFirst = pVector->pFirst;
    Element_140839FC0*& rLast = pVector->pLast;
    Element_140839FC0*& rEnd = pVector->pEnd;
    if (rFirst) {
        DestroyRange_140839FC0(rFirst, rLast);
        Deallocate_140839FC0(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}
