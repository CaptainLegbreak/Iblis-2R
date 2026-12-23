struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Owner_1405A2080
{
    char pad_0000[0x110];           // 0x000
    void* pData;                    // 0x110
    char pad_0118[0x8];             // 0x118
    long long nCapacity;            // 0x120
    char pad_0128[0xA0];            // 0x128
    void* p1C8;                     // 0x1C8
    char pad_01D0[0x10];            // 0x1D0
    void* p1E0;                     // 0x1E0
};


void sub_00000001405A2080(Owner_1405A2080*); // 0x00000001405A2080
struct Vector_1408B77B0
{
    Owner_1405A2080* pBegin;              // 0x00
    Owner_1405A2080* pEnd;                // 0x08
    Owner_1405A2080* pCapacity;           // 0x10
};

inline void DestroyRange_1408B77B0(Owner_1405A2080* pFirst, Owner_1405A2080* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001405A2080(pFirst);
}
inline void Deallocate_1408B77B0(Owner_1405A2080* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001408B77B0
void sub_00000001408B77B0(Vector_1408B77B0* pVector, Owner_1405A2080* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Owner_1405A2080*& rFirst = pVector->pBegin;
    Owner_1405A2080*& rLast = pVector->pEnd;
    Owner_1405A2080*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1408B77B0(rFirst, rLast);
        Deallocate_1408B77B0(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}


