struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_14066C480
{
    void* pKey;                             // 0x00
    void (*pfnRelease)(void* pData);        // 0x08
    void* pData;                            // 0x10
    char unk0x18[0x30 - 0x18];
};
struct Vector_14066C480
{
    Element_14066C480* pBegin;   // 0x00
    Element_14066C480* pEnd;   // 0x08
    Element_14066C480* pCapacity;   // 0x10
};
inline void DestroyRange_14066C480(Element_14066C480* pFirst, Element_14066C480* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        if (pFirst->pData)
            pFirst->pfnRelease(pFirst->pData);
}
// 0x000000014066C480
void sub_000000014066C480(Vector_14066C480* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14066C480(pVector->pBegin, pVector->pEnd);
        Element_14066C480* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
