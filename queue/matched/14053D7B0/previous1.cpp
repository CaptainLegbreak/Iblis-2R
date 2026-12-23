// Releases a vector of 48-byte entries: marks every entry dead, frees the storage through the allocator, and leaves
// the vector empty.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Entry_14053D7B0
{
    char unk0x00[0x20];
    bool bLive;   // 0x20
    char unk0x21[0x0F];
};
struct Vector_14053D7B0
{
    Entry_14053D7B0* pBegin;   // 0x00
    Entry_14053D7B0* pEnd;   // 0x08
    Entry_14053D7B0* pCapacity;   // 0x10
};

inline void DestroyRange_14053D7B0(Entry_14053D7B0* pFirst, Entry_14053D7B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->bLive = false;
}

// 0x000000014053D7B0
void sub_000000014053D7B0(Vector_14053D7B0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14053D7B0(pVector->pBegin, pVector->pEnd);
        Entry_14053D7B0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
