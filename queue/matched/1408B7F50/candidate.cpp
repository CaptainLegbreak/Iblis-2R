struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_1405B7240;
struct Array_1405A25B0 { Element_1405B7240* pData; long long nCount,nCapacity; };
struct Pair_1405A25B0 { Array_1405A25B0 tFirst,tSecond; };
void sub_00000001405A25B0(Pair_1405A25B0* pElement);   // 0x00000001405A25B0

struct Vector_1408B7F50
{
    Pair_1405A25B0* pBegin;              // 0x00
    Pair_1405A25B0* pEnd;                // 0x08
    Pair_1405A25B0* pCapacity;           // 0x10
};

inline void DestroyRange_1408B7F50(Pair_1405A25B0* pFirst, Pair_1405A25B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001405A25B0(pFirst);
}
inline void Deallocate_1408B7F50(Pair_1405A25B0* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001408B7F50
void sub_00000001408B7F50(Vector_1408B7F50* pVector, Pair_1405A25B0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Pair_1405A25B0*& rFirst = pVector->pBegin;
    Pair_1405A25B0*& rLast = pVector->pEnd;
    Pair_1405A25B0*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1408B7F50(rFirst, rLast);
        Deallocate_1408B7F50(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}


