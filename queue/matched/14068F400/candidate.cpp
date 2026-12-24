// Ported by tools/clone_port.py from the verified 0x00000001406A03F0 (sub_00000001406A03F0): the same code once relocations are masked.
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_140685E70 { char _unk0x00[0x20]; };
void Member_14006EFD0(Element_140685E70* pElement);   // 0x0000000140077120
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Vector_1406899A0
{
    Element_140685E70* pBegin;              // 0x00
    Element_140685E70* pEnd;                // 0x08
    Element_140685E70* pCapacity;           // 0x10
};

inline void DestroyRange_1406A03F0(Element_140685E70* pFirst, Element_140685E70* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        Member_14006EFD0(pFirst);
}
inline void Deallocate_1406A03F0(Element_140685E70* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x000000014068F400
void sub_000000014068F400(Vector_1406899A0* pVector, Element_140685E70* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140685E70*& rFirst = pVector->pBegin;
    Element_140685E70*& rLast = pVector->pEnd;
    Element_140685E70*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1406A03F0(rFirst, rLast);
        Deallocate_1406A03F0(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}
