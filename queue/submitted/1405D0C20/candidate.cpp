struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_140575440 { char aData[0x250];
 ~Element_140575440(); // 0x000000014057D210
};


struct Vector_1405D0C20
{
    Element_140575440* pBegin;              // 0x00
    Element_140575440* pEnd;                // 0x08
    Element_140575440* pCapacity;           // 0x10
};

inline void DestroyRange_1405D0C20(Element_140575440* pFirst, Element_140575440* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140575440();
}
inline void Deallocate_1405D0C20(Element_140575440* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001405D0C20
void sub_00000001405D0C20(Vector_1405D0C20* pVector, Element_140575440* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140575440*& rFirst = pVector->pBegin;
    Element_140575440*& rLast = pVector->pEnd;
    Element_140575440*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1405D0C20(rFirst, rLast);
        Deallocate_1405D0C20(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}


