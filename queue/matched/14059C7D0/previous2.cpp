extern const void* const g_0000000141658BC0;   // 0x0000000141658BC0
struct HandleArray_14057EB70;
void sub_000000014057EB70(HandleArray_14057EB70* pArray);   // 0x000000014057EB70
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_14059C7D0
{
    const void* pVtbl;       // 0x00
    char aValue[0x28];       // 0x08
};
struct Vector_14059C7D0
{
    Element_14059C7D0* pBegin;   // 0x00
    Element_14059C7D0* pEnd;     // 0x08
    Element_14059C7D0* pCap;     // 0x10
};
// 0x000000014059C7D0
void sub_000000014059C7D0(Vector_14059C7D0* pVector)
{
    if (pVector->pBegin)
    {
        Element_14059C7D0* pEnd = pVector->pEnd;
        for (Element_14059C7D0* pElement = pVector->pBegin; pElement != pEnd; ++pElement)
        {
            sub_000000014057EB70((HandleArray_14057EB70*)pElement->aValue);
            pElement->pVtbl = g_0000000141658BC0;
        }
        Element_14059C7D0* pOld = pVector->pBegin;
        if (pOld)
            sub_00000001406DC3E0()->Free(pOld);
        pVector->pBegin = nullptr;
        pVector->pEnd = nullptr;
        pVector->pCap = nullptr;
    }
}
