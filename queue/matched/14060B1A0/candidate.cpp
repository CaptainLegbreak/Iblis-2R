struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct alignas(8) FullEntry_14060B1A0 { char data[0x6B0]; };
struct Object_00000001405A2960;
void sub_00000001405A2960(Object_00000001405A2960* pElement);   // 0x00000001405A2960

struct Vector_14060B1A0
{
    FullEntry_14060B1A0* pBegin;              // 0x00
    FullEntry_14060B1A0* pEnd;                // 0x08
    FullEntry_14060B1A0* pCapacity;           // 0x10
};

inline void DestroyRange_14060B1A0(FullEntry_14060B1A0* pFirst, FullEntry_14060B1A0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001405A2960((Object_00000001405A2960*)pFirst);
}
inline void Deallocate_14060B1A0(FullEntry_14060B1A0* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x000000014060B1A0
void sub_000000014060B1A0(Vector_14060B1A0* pVector, FullEntry_14060B1A0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    FullEntry_14060B1A0*& rFirst = pVector->pBegin;
    FullEntry_14060B1A0*& rLast = pVector->pEnd;
    FullEntry_14060B1A0*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_14060B1A0(rFirst, rLast);
        Deallocate_14060B1A0(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}

