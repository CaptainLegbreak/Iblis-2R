struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct alignas(8) FullEntry_1406A0C50 { char data[0xB98]; };
struct Array_0000000140077270;
void sub_0000000140077270(Array_0000000140077270* pElement);   // 0x0000000140077270

struct Vector_1406A0C50
{
    FullEntry_1406A0C50* pBegin;              // 0x00
    FullEntry_1406A0C50* pEnd;                // 0x08
    FullEntry_1406A0C50* pCapacity;           // 0x10
};

inline void DestroyRange_1406A0C50(FullEntry_1406A0C50* pFirst, FullEntry_1406A0C50* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140077270((Array_0000000140077270*)pFirst);
}
inline void Deallocate_1406A0C50(FullEntry_1406A0C50* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001406A0C50
void sub_00000001406A0C50(Vector_1406A0C50* pVector, FullEntry_1406A0C50* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    FullEntry_1406A0C50*& rFirst = pVector->pBegin;
    FullEntry_1406A0C50*& rLast = pVector->pEnd;
    FullEntry_1406A0C50*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1406A0C50(rFirst, rLast);
        Deallocate_1406A0C50(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}


