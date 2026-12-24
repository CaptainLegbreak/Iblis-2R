extern const void* const g_0000000141576E20;   // 0x0000000141576E20
struct HandleArray_140510160;
void sub_0000000140510160(HandleArray_140510160* pArray);   // 0x0000000140510160

struct Element_140507890
{
    const void* pVtbl;       // 0x00
    char aValue[0x28];       // 0x08
};

struct Owner_140507890
{
    char pad0[0x38];
    Element_140507890* pBegin;   // 0x38
    Element_140507890* pEnd;     // 0x40
};

// Clears the element array: destroys each element's value, puts back the base vtable, and empties the range.
// 0x0000000140507890
void sub_0000000140507890(Owner_140507890* pOwner)
{
    Element_140507890* pEnd = pOwner->pEnd;
    for (Element_140507890* pElement = pOwner->pBegin; pElement != pEnd; ++pElement)
    {
        sub_0000000140510160((HandleArray_140510160*)pElement->aValue);
        pElement->pVtbl = g_0000000141576E20;
    }
    pOwner->pEnd = pOwner->pBegin;
}
