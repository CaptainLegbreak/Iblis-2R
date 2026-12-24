struct Element_14050F960;
struct PointerArray_14050F960;
void sub_000000014050F960(PointerArray_14050F960* pArray);   // 0x000000014050F960
struct SmallArray_140509E80
{
    Element_14050F960* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x80];                    // 0x18

    SmallArray_140509E80()
    {
        pData = reinterpret_cast<Element_14050F960*>(aInline);
        nCount = 0;
        nCapacity = 0x10;
        bNotOwned = 1;
    }
};
struct Array_140510050;
void sub_0000000140510050(Array_140510050* pThis, Array_140510050* pOther);   // 0x0000000140510050
inline void Release_140509E80(SmallArray_140509E80* pArray)
{
    sub_000000014050F960(reinterpret_cast<PointerArray_14050F960*>(pArray));
}
inline void Assign_140509E80(SmallArray_140509E80* pThis, const SmallArray_140509E80* pOther)
{
    if (pThis != pOther)
    {
        Release_140509E80(pThis);
        sub_0000000140510050(reinterpret_cast<Array_140510050*>(pThis), (Array_140510050*)(reinterpret_cast<const Array_140510050*>(pOther)));
    }
}
struct Owner_140509E80
{
    char aUnk00[0x38];
    SmallArray_140509E80* pFirst;           // 0x38
    SmallArray_140509E80* pLast;            // 0x40
};
// Swaps two entries of the vector of 0x98-byte small arrays through a temporary.
// 0x0000000140509F50
void sub_0000000140509F50(Owner_140509E80* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    SmallArray_140509E80* pA = &pThis->pFirst[nFirst];
    SmallArray_140509E80* pB = &pThis->pFirst[nSecond];
    SmallArray_140509E80 tTemp;
    sub_0000000140510050(reinterpret_cast<Array_140510050*>(&tTemp), (Array_140510050*)(reinterpret_cast<const Array_140510050*>(pA)));
    Assign_140509E80(pA, pB);
    Assign_140509E80(pB, &tTemp);
    Release_140509E80(&tTemp);
}
