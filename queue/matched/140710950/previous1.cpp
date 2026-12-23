struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct alignas(8) FullEntry_140710950 { char data[0xB98]; };
struct Array_0000000140085F80;
void sub_0000000140085F80(Array_0000000140085F80* pElement);   // 0x0000000140085F80

struct Vector_140710950
{
    FullEntry_140710950* pBegin;              // 0x00
    FullEntry_140710950* pEnd;                // 0x08
    FullEntry_140710950* pCapacity;           // 0x10
};

inline void DestroyRange_140710950(FullEntry_140710950* pFirst, FullEntry_140710950* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140085F80((Array_0000000140085F80*)pFirst);
}
inline void Deallocate_140710950(FullEntry_140710950* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x0000000140710950
void sub_0000000140710950(Vector_140710950* pVector, FullEntry_140710950* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    FullEntry_140710950*& rFirst = pVector->pBegin;
    FullEntry_140710950*& rLast = pVector->pEnd;
    FullEntry_140710950*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_140710950(rFirst, rLast);
        Deallocate_140710950(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}


