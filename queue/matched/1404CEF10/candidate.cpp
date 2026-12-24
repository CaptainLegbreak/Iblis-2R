// Releases a vector of 48-byte entries: marks every entry dead, frees the storage through the allocator, and leaves
// the vector empty.
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Entry_1404CEF10
{
    char unk0x00[0x20];
    bool bLive;   // 0x20
    char unk0x21[0x0F];
};
struct Vector_1404CEF10
{
    Entry_1404CEF10* pBegin;   // 0x00
    Entry_1404CEF10* pEnd;   // 0x08
    Entry_1404CEF10* pCapacity;   // 0x10
};

inline void DestroyRange_1404CEF10(Entry_1404CEF10* pFirst, Entry_1404CEF10* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->bLive = false;
}

// 0x00000001404CEF10
void sub_00000001404CEF10(Vector_1404CEF10* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1404CEF10(pVector->pBegin, pVector->pEnd);
        Entry_1404CEF10* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
