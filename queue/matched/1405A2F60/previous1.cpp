struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct sub_000000014057A290_Element { char _unk0x00[0xD0]; };
void sub_000000014057DF90(sub_000000014057A290_Element* pElement);   // 0x000000014057DF90

struct Vector_1405A2F60
{
    sub_000000014057A290_Element* pBegin;              // 0x00
    sub_000000014057A290_Element* pEnd;                // 0x08
    sub_000000014057A290_Element* pCapacity;           // 0x10
};

inline void DestroyRange_1405A2F60(sub_000000014057A290_Element* pFirst, sub_000000014057A290_Element* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014057DF90(pFirst);
}
inline void Deallocate_1405A2F60(sub_000000014057A290_Element* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001405A2F60
void sub_00000001405A2F60(Vector_1405A2F60* pVector, sub_000000014057A290_Element* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    sub_000000014057A290_Element*& rFirst = pVector->pBegin;
    sub_000000014057A290_Element*& rLast = pVector->pEnd;
    sub_000000014057A290_Element*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1405A2F60(rFirst, rLast);
        Deallocate_1405A2F60(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}

