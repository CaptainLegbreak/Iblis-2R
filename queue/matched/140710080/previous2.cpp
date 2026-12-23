struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Array_0000000140085F80
{
    char aData[0xB98];
};
void sub_0000000140085F80(Array_0000000140085F80* pArray);   // 0x0000000140085F80

struct Vector_140710080
{
    Array_0000000140085F80* pBegin;              // 0x00
    Array_0000000140085F80* pEnd;                // 0x08
    Array_0000000140085F80* pCapacity;           // 0x10
};

inline void DestroyRange_140710080(Array_0000000140085F80* pFirst, Array_0000000140085F80* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140085F80(pFirst);
}

// Releases a vector of 0xB98-byte elements: destroys each, frees the storage, and leaves the vector empty.
// 0x0000000140710080
void sub_0000000140710080(Vector_140710080* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_140710080(pVector->pBegin, pVector->pEnd);
        Array_0000000140085F80* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
