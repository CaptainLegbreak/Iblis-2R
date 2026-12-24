extern const void* const g_0000000141576E20;   // 0x0000000141576E20
struct HandleArray_140510160;
void sub_0000000140510160(HandleArray_140510160* pArray);   // 0x0000000140510160
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_14052DEA0
{
    const void* pVtbl;       // 0x00
    char aValue[0x28];       // 0x08
};
struct Vector_14052DEA0
{
    Element_14052DEA0* pBegin;   // 0x00
    Element_14052DEA0* pEnd;     // 0x08
    Element_14052DEA0* pCap;     // 0x10
};
// 0x000000014052DEA0
void sub_000000014052DEA0(Vector_14052DEA0* pVector)
{
    if (pVector->pBegin)
    {
        Element_14052DEA0* pEnd = pVector->pEnd;
        for (Element_14052DEA0* pElement = pVector->pBegin; pElement != pEnd; ++pElement)
        {
            sub_0000000140510160((HandleArray_140510160*)pElement->aValue);
            pElement->pVtbl = g_0000000141576E20;
        }
        Element_14052DEA0* pOld = pVector->pBegin;
        if (pOld)
            sub_000000014066C7B0()->Free(pOld);
        pVector->pBegin = nullptr;
        pVector->pEnd = nullptr;
        pVector->pCap = nullptr;
    }
}
