// Removes the entry at an index from a vector of 0x418-byte small arrays (sixteen 0x40-byte elements inline) by
// moving the last entry into its place, then dropping the last entry.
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
// 0x0000000140509E80
void sub_0000000140509E80(Owner_140509E80* pThis, unsigned long long nIndex)
{
    SmallArray_140509E80 tLast;
    sub_0000000140510050(reinterpret_cast<Array_140510050*>(&tLast), (Array_140510050*)(reinterpret_cast<const Array_140510050*>(pThis->pLast - 1)));
    Assign_140509E80(&pThis->pFirst[nIndex], &tLast);
    Release_140509E80(pThis->pLast - 1);
    --pThis->pLast;
    Release_140509E80(&tLast);
}
