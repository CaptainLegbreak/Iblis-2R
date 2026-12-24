struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Owner_140533750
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


void sub_0000000140533750(Owner_140533750*); // 0x0000000140533750
struct Vector_140846330
{
    Owner_140533750* pBegin;              // 0x00
    Owner_140533750* pEnd;                // 0x08
    Owner_140533750* pCapacity;           // 0x10
};

inline void DestroyRange_140846330(Owner_140533750* pFirst, Owner_140533750* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140533750(pFirst);
}
inline void Deallocate_140846330(Owner_140533750* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x0000000140846330
void sub_0000000140846330(Vector_140846330* pVector, Owner_140533750* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Owner_140533750*& rFirst = pVector->pBegin;
    Owner_140533750*& rLast = pVector->pEnd;
    Owner_140533750*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_140846330(rFirst, rLast);
        Deallocate_140846330(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}


