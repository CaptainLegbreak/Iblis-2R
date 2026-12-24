typedef unsigned long long size_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

// A 0xC8-byte element whose first member is a buffer it owns unless its capacity is negative.
struct Element_1407C8E00
{
    void* pData;                        // 0x00
    size_t nSize;                       // 0x08
    long long nCapacity;                // 0x10
    char pad18[0xB0];

    ~Element_1407C8E00()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

inline void DestroyRange_1407C8E00(Element_1407C8E00* pFirst, Element_1407C8E00* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_1407C8E00();
}

inline void Deallocate_1407C8E00(Element_1407C8E00* p)
{
    if (p)
        sub_000000014066C7B0()->Free(p);
}

struct Vector_1407C8E00
{
    Element_1407C8E00* pFirst;          // 0x00
    Element_1407C8E00* pLast;           // 0x08
    Element_1407C8E00* pEnd;            // 0x10
};

// std::vector::_Change_array: destroys and frees the old elements, then takes over the new array.
// 0x00000001407C8E00
// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001407C8E00
void sub_00000001407C8E00(Vector_1407C8E00* pVector, Element_1407C8E00* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_1407C8E00*& rFirst = pVector->pFirst;
    Element_1407C8E00*& rLast = pVector->pLast;
    Element_1407C8E00*& rEnd = pVector->pEnd;
    if (rFirst) {
        DestroyRange_1407C8E00(rFirst, rLast);
        Deallocate_1407C8E00(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}
