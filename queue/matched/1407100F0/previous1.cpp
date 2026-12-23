struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_1406F5AA0 { char _unk0x00[0x20]; };
void sub_00000001406F5FD0(Element_1406F5AA0* pElement);   // 0x00000001406F5FD0

struct Vector_1406F95D0
{
    Element_1406F5AA0* pBegin;              // 0x00
    Element_1406F5AA0* pEnd;                // 0x08
    Element_1406F5AA0* pCapacity;           // 0x10
};

inline void DestroyRange_1407100F0(Element_1406F5AA0* pFirst, Element_1406F5AA0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001406F5FD0(pFirst);
}
inline void Deallocate_1407100F0(Element_1406F5AA0* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001407100F0
void sub_00000001407100F0(Vector_1406F95D0* pVector, Element_1406F5AA0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_1406F5AA0*& rFirst = pVector->pBegin;
    Element_1406F5AA0*& rLast = pVector->pEnd;
    Element_1406F5AA0*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1407100F0(rFirst, rLast);
        Deallocate_1407100F0(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}
