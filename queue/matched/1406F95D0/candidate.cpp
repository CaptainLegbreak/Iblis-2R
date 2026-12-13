struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1406F5AA0 { char _unk0x00[0x20]; };
void sub_00000001406F5FD0(Element_1406F5AA0* pElement);   // 0x00000001406F5FD0

struct Vector_1406F95D0
{
    Element_1406F5AA0* pBegin;              // 0x00
    Element_1406F5AA0* pEnd;                // 0x08
    Element_1406F5AA0* pCapacity;           // 0x10
};

inline void DestroyRange_1406F95D0(Element_1406F5AA0* pFirst, Element_1406F5AA0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001406F5FD0(pFirst);
}

// Releases a vector of 0x20-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x00000001406F95D0
void sub_00000001406F95D0(Vector_1406F95D0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1406F95D0(pVector->pBegin, pVector->pEnd);
        Element_1406F5AA0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
