// Removes the entry at an index from a vector of 0x418-byte small arrays (sixteen 0x40-byte elements inline) by
// moving the last entry into its place, then dropping the last entry.
struct Element_1405A3480;
struct Array_1405A3480;
void sub_00000001405A3480(Array_1405A3480* pArray);   // 0x00000001405A3480
struct SmallArray_1405A0CB0
{
    Element_1405A3480* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x400];                    // 0x18

    SmallArray_1405A0CB0()
    {
        pData = reinterpret_cast<Element_1405A3480*>(aInline);
        nCount = 0;
        nCapacity = 0x10;
        bNotOwned = 1;
    }
};
void sub_00000001405A3500(SmallArray_1405A0CB0* pThis, const SmallArray_1405A0CB0* pOther);   // 0x00000001405A3500
inline void Release_1405A0CB0(SmallArray_1405A0CB0* pArray)
{
    sub_00000001405A3480(reinterpret_cast<Array_1405A3480*>(pArray));
}
inline void Assign_1405A0CB0(SmallArray_1405A0CB0* pThis, const SmallArray_1405A0CB0* pOther)
{
    if (pThis != pOther)
    {
        Release_1405A0CB0(pThis);
        sub_00000001405A3500(pThis, pOther);
    }
}
struct Owner_1405A0CB0
{
    char aUnk00[0x38];
    SmallArray_1405A0CB0* pFirst;           // 0x38
    SmallArray_1405A0CB0* pLast;            // 0x40
};
// 0x00000001405A0CB0
void sub_00000001405A0CB0(Owner_1405A0CB0* pThis, unsigned long long nIndex)
{
    SmallArray_1405A0CB0 tLast;
    sub_00000001405A3500(&tLast, pThis->pLast - 1);
    Assign_1405A0CB0(&pThis->pFirst[nIndex], &tLast);
    Release_1405A0CB0(pThis->pLast - 1);
    --pThis->pLast;
    Release_1405A0CB0(&tLast);
}
