struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Entry_1405A4E50 { void* pOwned; char opaque[16]; };
void Release(void* pOwned); // 0x00000001408DF3D0
// iblis: differs the entry owner pointer is passed in rcx here.

struct Vector_1405A4E50
{
    Entry_1405A4E50* pBegin;              // 0x00
    Entry_1405A4E50* pEnd;                // 0x08
    Entry_1405A4E50* pCapacity;           // 0x10
};

inline void DestroyRange_1405A4E50(Entry_1405A4E50* pFirst, Entry_1405A4E50* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        if(pFirst->pOwned)Release(pFirst->pOwned);
}
inline void Deallocate_1405A4E50(Entry_1405A4E50* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001405A4E50
void sub_00000001405A4E50(Vector_1405A4E50* pVector, Entry_1405A4E50* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Entry_1405A4E50*& rFirst = pVector->pBegin;
    Entry_1405A4E50*& rLast = pVector->pEnd;
    Entry_1405A4E50*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1405A4E50(rFirst, rLast);
        Deallocate_1405A4E50(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}

