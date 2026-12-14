struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14053CBF0;
void sub_000000014053CBF0(Element_14053CBF0* pFirst, Element_14053CBF0* pLast);   // 0x000000014053CBF0

// A negative capacity word marks storage the array does not own.
struct Array_0000000140539280
{
    Element_14053CBF0* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10

    Array_0000000140539280& operator=(const Array_0000000140539280& tOther);
};

void sub_0000000140539FE0(Array_0000000140539280* pDest, const Array_0000000140539280* pSrc);   // 0x0000000140539FE0

inline Array_0000000140539280& Array_0000000140539280::operator=(const Array_0000000140539280& tOther)
{
    if (this != &tOther)
    {
        sub_000000014053CBF0(pData, reinterpret_cast<Element_14053CBF0*>(reinterpret_cast<char*>(pData) + nCount * 0x20));
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
        sub_0000000140539FE0(this, &tOther);
    }
    return *this;
}

struct Entry_0000000140539280
{
    void* pKey;                                 // 0x00
    Array_0000000140539280 tValues;             // 0x08
};

// Copy assignment: copies the key, then replaces the value array with a copy of the source's.
// 0x0000000140539280
Entry_0000000140539280* sub_0000000140539280(Entry_0000000140539280* pThis, const Entry_0000000140539280* pOther)
{
    pThis->pKey = pOther->pKey;
    pThis->tValues = pOther->tValues;
    return pThis;
}
