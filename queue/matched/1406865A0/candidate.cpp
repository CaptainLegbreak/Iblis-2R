struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_140509A30 { char aData[0x290];
 ~Element_140509A30(); // 0x000000014050F2E0
};


struct Vector_1406865A0
{
    Element_140509A30* pBegin;              // 0x00
    Element_140509A30* pEnd;                // 0x08
    Element_140509A30* pCapacity;           // 0x10
};

inline void DestroyRange_1406865A0(Element_140509A30* pFirst, Element_140509A30* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140509A30();
}
inline void Deallocate_1406865A0(Element_140509A30* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001406865A0
void sub_00000001406865A0(Vector_1406865A0* pVector, Element_140509A30* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140509A30*& rFirst = pVector->pBegin;
    Element_140509A30*& rLast = pVector->pEnd;
    Element_140509A30*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1406865A0(rFirst, rLast);
        Deallocate_1406865A0(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}



