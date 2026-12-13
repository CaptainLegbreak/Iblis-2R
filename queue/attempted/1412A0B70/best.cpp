// Clears the object's state fields, then runs the element teardown over its array and empties it.
struct Element_140A7D770
{
    char aData[0x10];
};
struct Array_1412A0B70
{
    Element_140A7D770* pData;
    unsigned long long nCount;
};
struct Owner_1412A0B70
{
    void* pUnk00;
    Array_1412A0B70* pArray;                    // 0x08
    int nFlags;                                 // 0x10
    int nUnk14;
    short nUnk18;                               // 0x18
};

void sub_0000000140A7D770(Element_140A7D770* pElement);   // 0x0000000140A7D770

// 0x00000001412A0B70
void sub_00000001412A0B70(Owner_1412A0B70* pOwner)
{
    if (pOwner->nFlags & 3)
        pOwner->nUnk18 = 0x101;
    pOwner->nFlags = 0;
    Array_1412A0B70* const* ppArray = &pOwner->pArray;
    if (*ppArray)
    {
        for (int i = 0; i < (*ppArray)->nCount; ++i)
            sub_0000000140A7D770(&(*ppArray)->pData[i]);
        (*ppArray)->nCount = 0;
    }
}
