struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_140506A30 { char aData[0x250];
 ~Element_140506A30(); // 0x000000014050E800
};


struct Vector_140562070
{
    Element_140506A30* pBegin;              // 0x00
    Element_140506A30* pEnd;                // 0x08
    Element_140506A30* pCapacity;           // 0x10
};

inline void DestroyRange_140562070(Element_140506A30* pFirst, Element_140506A30* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140506A30();
}
inline void Deallocate_140562070(Element_140506A30* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x0000000140562070
void sub_0000000140562070(Vector_140562070* pVector, Element_140506A30* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140506A30*& rFirst = pVector->pBegin;
    Element_140506A30*& rLast = pVector->pEnd;
    Element_140506A30*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_140562070(rFirst, rLast);
        Deallocate_140562070(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}


