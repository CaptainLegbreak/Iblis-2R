struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1404CE350;
void sub_00000001404CE350(Element_1404CE350* pFirst, Element_1404CE350* pLast);   // 0x00000001404CE350

// A negative capacity word marks storage the array does not own.
struct Array_00000001404CA9E0
{
    Element_1404CE350* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10

    Array_00000001404CA9E0& operator=(const Array_00000001404CA9E0& tOther);
};

void sub_00000001404CB740(Array_00000001404CA9E0* pDest, const Array_00000001404CA9E0* pSrc);   // 0x00000001404CB740

inline Array_00000001404CA9E0& Array_00000001404CA9E0::operator=(const Array_00000001404CA9E0& tOther)
{
    if (this != &tOther)
    {
        sub_00000001404CE350(pData, reinterpret_cast<Element_1404CE350*>(reinterpret_cast<char*>(pData) + nCount * 0x20));
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
        sub_00000001404CB740(this, &tOther);
    }
    return *this;
}

struct Entry_00000001404CA9E0
{
    void* pKey;                                 // 0x00
    Array_00000001404CA9E0 tValues;             // 0x08
};

// Copy assignment: copies the key, then replaces the value array with a copy of the source's.
// 0x00000001404CA9E0
Entry_00000001404CA9E0* sub_00000001404CA9E0(Entry_00000001404CA9E0* pThis, const Entry_00000001404CA9E0* pOther)
{
    pThis->pKey = pOther->pKey;
    pThis->tValues = pOther->tValues;
    return pThis;
}
