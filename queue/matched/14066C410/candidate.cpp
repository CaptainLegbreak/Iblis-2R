// 0x000000014066C410: destroys a vector of 0x28-byte entries, each holding a release callback and its context.
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Entry_14066C410
{
    char aData[0x18];
    void (*pfnRelease)(void* pContext);   // 0x18
    void* pContext;                       // 0x20
};
struct Vector_14066C410
{
    Entry_14066C410* pBegin;   // 0x00
    Entry_14066C410* pEnd;   // 0x08
    Entry_14066C410* pCapacity;   // 0x10
};
inline void DestroyRange_14066C410(Entry_14066C410* pFirst, Entry_14066C410* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->pContext)
            pFirst->pfnRelease(pFirst->pContext);
    }
}
// 0x000000014066C410
void sub_000000014066C410(Vector_14066C410* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14066C410(pVector->pBegin, pVector->pEnd);
        Entry_14066C410* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
