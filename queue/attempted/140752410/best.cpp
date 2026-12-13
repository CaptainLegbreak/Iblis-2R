// Resets the object's counters and runs the element teardown over its array, then empties the array.
struct Element_140A7D770
{
    char aData[0x10];
};
struct Array_140752410
{
    Element_140A7D770* pData;
    unsigned long long nCount;
};
struct Owner_140752410
{
    void* pUnk00;
    Array_140752410* pArray;                    // 0x08
    int nUnk10;                                 // 0x10
    long long nUnk18;                           // 0x18
    int nUnk20;                                 // 0x20
};

void sub_0000000140A7D770(Element_140A7D770* pElement);   // 0x0000000140A7D770

// 0x0000000140752410
void sub_0000000140752410(Owner_140752410* pOwner)
{
    pOwner->nUnk18 = 0;
    pOwner->nUnk20 = 0;
    pOwner->nUnk10 = 0;
    Array_140752410* const* ppArray = &pOwner->pArray;
    if ((*ppArray))
    {
        for (int i = 0; i < (*ppArray)->nCount; ++i)
            sub_0000000140A7D770(&(*ppArray)->pData[i]);
        (*ppArray)->nCount = 0;
    }
}
