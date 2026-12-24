struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

void Release(void* pMember);   // 0x000000014089C0D0
// iblis: differs takes the member it releases in rcx; the starter stubs elsewhere declare it with no parameters

struct Element_1407C4740
{
    char unk0x00[0x18];
    void* pValue;           // 0x18

    ~Element_1407C4740()
    {
        if (pValue)
            Release(pValue);
    }
};

struct Allocator_1407C4740
{
    void deallocate(Element_1407C4740* pMemory, unsigned long long nCount)
    {
        if (pMemory)
            sub_000000014066C7B0()->Free(pMemory);
    }
};

inline void DestroyRange_1407C4740(Element_1407C4740* pFirst, Element_1407C4740* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_1407C4740();
}

struct Vector_1407C4740
{
    Element_1407C4740* pBegin;      // 0x00
    Element_1407C4740* pEnd;        // 0x08
    Element_1407C4740* pCapacity;   // 0x10

    void ChangeArray(Element_1407C4740* pNew, unsigned long long nSize, unsigned long long nCapacity);
};

// Replaces a vector's storage of 0x20-byte elements: destroys the old elements (each releases the member at +0x18),
// frees the old block and takes the new one with its size and capacity (the standard vector's _Change_array).
// 0x00000001407C4740
void Vector_1407C4740::ChangeArray(Element_1407C4740* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_1407C4740*& pFirst = pBegin;
    Element_1407C4740*& pLast = pEnd;
    Element_1407C4740*& pLimit = pCapacity;
    if (pFirst)
    {
        DestroyRange_1407C4740(pFirst, pLast);
        Allocator_1407C4740().deallocate(pFirst, static_cast<unsigned long long>(pLimit - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pLimit = pNew + nCapacity;
}
