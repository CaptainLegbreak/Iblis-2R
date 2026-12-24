struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct alignas(8) FullEntry_14054CA80 { char data[0x250]; };
struct Owner_140172750;
void sub_0000000140172750(Owner_140172750* pElement);   // 0x0000000140172750

struct Vector_14054CA80
{
    FullEntry_14054CA80* pBegin;              // 0x00
    FullEntry_14054CA80* pEnd;                // 0x08
    FullEntry_14054CA80* pCapacity;           // 0x10
};

inline void DestroyRange_14054CA80(FullEntry_14054CA80* pFirst, FullEntry_14054CA80* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140172750((Owner_140172750*)pFirst);
}
inline void Deallocate_14054CA80(FullEntry_14054CA80* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x000000014054CA80
void sub_000000014054CA80(Vector_14054CA80* pVector, FullEntry_14054CA80* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    FullEntry_14054CA80*& rFirst = pVector->pBegin;
    FullEntry_14054CA80*& rLast = pVector->pEnd;
    FullEntry_14054CA80*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_14054CA80(rFirst, rLast);
        Deallocate_14054CA80(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}

