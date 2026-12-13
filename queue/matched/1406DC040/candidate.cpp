// 0x00000001406DC040: destroys a vector of 0x28-byte entries, each holding a release callback and its context.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Entry_1406DC040
{
    char aData[0x18];
    void (*pfnRelease)(void* pContext);   // 0x18
    void* pContext;                       // 0x20
};
struct Vector_1406DC040
{
    Entry_1406DC040* pBegin;   // 0x00
    Entry_1406DC040* pEnd;   // 0x08
    Entry_1406DC040* pCapacity;   // 0x10
};
inline void DestroyRange_1406DC040(Entry_1406DC040* pFirst, Entry_1406DC040* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->pContext)
            pFirst->pfnRelease(pFirst->pContext);
    }
}
// 0x00000001406DC040
void sub_00000001406DC040(Vector_1406DC040* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1406DC040(pVector->pBegin, pVector->pEnd);
        Entry_1406DC040* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
