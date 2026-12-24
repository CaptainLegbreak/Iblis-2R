#pragma strict_gs_check(on)
// Removes the element at an index from a vector of small arrays by moving the last element into its place, then
// dropping the last element.
struct Array_140510050
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    void* aInline[3];                       // 0x18

    Array_140510050()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 3;
        bNotOwned = 1;
    }
};
void sub_0000000140510050(Array_140510050* pThis, Array_140510050* pOther);   // 0x0000000140510050
struct PointerArray_140534AE0;
void sub_0000000140534AE0(PointerArray_140534AE0* pArray);   // 0x0000000140534AE0
inline void Release_140530300(Array_140510050* pArray)
{
    sub_0000000140534AE0(reinterpret_cast<PointerArray_140534AE0*>(pArray));
}
inline void Assign_140530300(Array_140510050* pThis, const Array_140510050* pOther)
{
    if (pThis != pOther)
    {
        Release_140530300(pThis);
        sub_0000000140510050(pThis, (Array_140510050*)pOther);
    }
}
struct Owner_140530300
{
    char aUnk00[0x38];
    Array_140510050* pFirst;           // 0x38
    Array_140510050* pLast;            // 0x40
};
// 0x0000000140530300
void sub_0000000140530300(Owner_140530300* pThis, unsigned long long nIndex)
{
    Array_140510050 tLast;
    sub_0000000140510050(&tLast, (Array_140510050*)(pThis->pLast - 1));
    Assign_140530300(&pThis->pFirst[nIndex], &tLast);
    Release_140530300(pThis->pLast - 1);
    --pThis->pLast;
    Release_140530300(&tLast);
}
