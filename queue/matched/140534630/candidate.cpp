struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_14050F580 { 
    ~Element_14050F580();   // 0x000000014050F580
char _unk0x00[0xD0]; };

struct Vector_140534630
{
    Element_14050F580* pBegin;              // 0x00
    Element_14050F580* pEnd;                // 0x08
    Element_14050F580* pCapacity;           // 0x10
};

inline void DestroyRange_140534630(Element_14050F580* pFirst, Element_14050F580* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_14050F580();
}
inline void Deallocate_140534630(Element_14050F580* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x0000000140534630
void sub_0000000140534630(Vector_140534630* pVector, Element_14050F580* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_14050F580*& rFirst = pVector->pBegin;
    Element_14050F580*& rLast = pVector->pEnd;
    Element_14050F580*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_140534630(rFirst, rLast);
        Deallocate_140534630(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}

