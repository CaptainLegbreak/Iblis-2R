// Clears the object's state fields, then runs the element teardown over its array and empties it.
struct Element_140A7D770
{
    char aData[0x10];
};
struct Array_1412BEA00
{
    Element_140A7D770* pData;
    unsigned long long nCount;
};
void sub_0000000140A7D770(Element_140A7D770* pElement);   // 0x0000000140A7D770

struct Owner_1412BEA00
{
    void* pUnk00;
    Array_1412BEA00* pArray;                    // 0x08
    int nUnk10;                                 // 0x10
    int nUnk14;
    short nUnk18;                               // 0x18
    char nUnk1A;                                // 0x1A

    __forceinline void ClearArray()
    {
        if (pArray)
        {
            for (int i = 0; i < pArray->nCount; ++i)
                sub_0000000140A7D770(&pArray->pData[i]);
            pArray->nCount = 0;
        }
    }
};


// 0x00000001412BEA00
void sub_00000001412BEA00(Owner_1412BEA00* pOwner)
{
    pOwner->nUnk18 = 0;
    pOwner->nUnk1A = 0;
    pOwner->nUnk10 = 0;
    pOwner->ClearArray();
}
