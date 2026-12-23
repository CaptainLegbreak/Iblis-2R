#pragma strict_gs_check(on)
// Removes the element at an index from a vector of small arrays by moving the last element into its place, then
// dropping the last element.
struct Array_14057EA60
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    void* aInline[3];                       // 0x18

    Array_14057EA60()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 3;
        bNotOwned = 1;
    }
};
void sub_000000014057EA60(Array_14057EA60* pThis, Array_14057EA60* pOther);   // 0x000000014057EA60
struct PointerArray_1405A3410;
void sub_00000001405A3410(PointerArray_1405A3410* pArray);   // 0x00000001405A3410
inline void Release_14059EC30(Array_14057EA60* pArray)
{
    sub_00000001405A3410(reinterpret_cast<PointerArray_1405A3410*>(pArray));
}
inline void Assign_14059EC30(Array_14057EA60* pThis, const Array_14057EA60* pOther)
{
    if (pThis != pOther)
    {
        Release_14059EC30(pThis);
        sub_000000014057EA60(pThis, (Array_14057EA60*)pOther);
    }
}
struct Owner_14059EC30
{
    char aUnk00[0x38];
    Array_14057EA60* pFirst;           // 0x38
    Array_14057EA60* pLast;            // 0x40
};
// 0x000000014059EC30
void sub_000000014059EC30(Owner_14059EC30* pThis, unsigned long long nIndex)
{
    Array_14057EA60 tLast;
    sub_000000014057EA60(&tLast, (Array_14057EA60*)(pThis->pLast - 1));
    Assign_14059EC30(&pThis->pFirst[nIndex], &tLast);
    Release_14059EC30(pThis->pLast - 1);
    --pThis->pLast;
    Release_14059EC30(&tLast);
}
