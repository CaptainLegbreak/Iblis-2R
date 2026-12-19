struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_140578440 { char aData[0x290];
 ~Element_140578440(); // 0x000000014057DCF0
};


struct Vector_1406F61D0
{
    Element_140578440* pBegin;              // 0x00
    Element_140578440* pEnd;                // 0x08
    Element_140578440* pCapacity;           // 0x10
};

inline void DestroyRange_1406F61D0(Element_140578440* pFirst, Element_140578440* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140578440();
}
inline void Deallocate_1406F61D0(Element_140578440* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001406F61D0
void sub_00000001406F61D0(Vector_1406F61D0* pVector, Element_140578440* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140578440*& rFirst = pVector->pBegin;
    Element_140578440*& rLast = pVector->pEnd;
    Element_140578440*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1406F61D0(rFirst, rLast);
        Deallocate_1406F61D0(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}



