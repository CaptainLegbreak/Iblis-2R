struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Entry_140613E40 { void* pOwned; char opaque[16]; };
void sub_0000000140950CC0(void* pOwned); // 0x0000000140950CC0
// iblis: differs the entry owner pointer is passed in rcx here.

struct Vector_140613E40
{
    Entry_140613E40* pBegin;              // 0x00
    Entry_140613E40* pEnd;                // 0x08
    Entry_140613E40* pCapacity;           // 0x10
};

inline void DestroyRange_140613E40(Entry_140613E40* pFirst, Entry_140613E40* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        if(pFirst->pOwned)sub_0000000140950CC0(pFirst->pOwned);
}
inline void Deallocate_140613E40(Entry_140613E40* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x0000000140613E40
void sub_0000000140613E40(Vector_140613E40* pVector, Entry_140613E40* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Entry_140613E40*& rFirst = pVector->pBegin;
    Entry_140613E40*& rLast = pVector->pEnd;
    Entry_140613E40*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_140613E40(rFirst, rLast);
        Deallocate_140613E40(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}

