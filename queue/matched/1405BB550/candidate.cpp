struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct alignas(8) FullEntry_1405BB550 { char data[0x250]; };
struct Owner_1401B00A0;
void sub_00000001401B00A0(Owner_1401B00A0* pElement);   // 0x00000001401B00A0

struct Vector_1405BB550
{
    FullEntry_1405BB550* pBegin;              // 0x00
    FullEntry_1405BB550* pEnd;                // 0x08
    FullEntry_1405BB550* pCapacity;           // 0x10
};

inline void DestroyRange_1405BB550(FullEntry_1405BB550* pFirst, FullEntry_1405BB550* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001401B00A0((Owner_1401B00A0*)pFirst);
}
inline void Deallocate_1405BB550(FullEntry_1405BB550* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001405BB550
void sub_00000001405BB550(Vector_1405BB550* pVector, FullEntry_1405BB550* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    FullEntry_1405BB550*& rFirst = pVector->pBegin;
    FullEntry_1405BB550*& rLast = pVector->pEnd;
    FullEntry_1405BB550*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1405BB550(rFirst, rLast);
        Deallocate_1405BB550(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}

