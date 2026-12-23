extern const void* const g_0000000141658BC0;   // 0x0000000141658BC0
struct HandleArray_14057EB70;
void sub_000000014057EB70(HandleArray_14057EB70* pArray);   // 0x000000014057EB70

struct Element_1405762A0
{
    const void* pVtbl;       // 0x00
    char aValue[0x28];       // 0x08
};

struct Owner_1405762A0
{
    char pad0[0x38];
    Element_1405762A0* pBegin;   // 0x38
    Element_1405762A0* pEnd;     // 0x40
};

// Clears the element array: destroys each element's value, puts back the base vtable, and empties the range.
// 0x00000001405762A0
void sub_00000001405762A0(Owner_1405762A0* pOwner)
{
    Element_1405762A0* pEnd = pOwner->pEnd;
    for (Element_1405762A0* pElement = pOwner->pBegin; pElement != pEnd; ++pElement)
    {
        sub_000000014057EB70((HandleArray_14057EB70*)pElement->aValue);
        pElement->pVtbl = g_0000000141658BC0;
    }
    pOwner->pEnd = pOwner->pBegin;
}
