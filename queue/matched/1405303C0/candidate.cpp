#pragma strict_gs_check(on)
// Swaps two elements of a vector of small arrays through a temporary.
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
inline void Release_1405303C0(Array_140510050* pArray)
{
    sub_0000000140534AE0(reinterpret_cast<PointerArray_140534AE0*>(pArray));
}
inline void Assign_1405303C0(Array_140510050* pThis, const Array_140510050* pOther)
{
    if (pThis != pOther)
    {
        Release_1405303C0(pThis);
        sub_0000000140510050(pThis, (Array_140510050*)pOther);
    }
}
struct Owner_1405303C0
{
    char aUnk00[0x38];
    Array_140510050* pFirst;           // 0x38
    Array_140510050* pLast;            // 0x40
};
// 0x00000001405303C0
void sub_00000001405303C0(Owner_1405303C0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Array_140510050* pFirst = &pThis->pFirst[nFirst];
    Array_140510050* pSecond = &pThis->pFirst[nSecond];
    Array_140510050 tTemp;
    sub_0000000140510050(&tTemp, (Array_140510050*)pFirst);
    Assign_1405303C0(pFirst, pSecond);
    Assign_1405303C0(pSecond, &tTemp);
    Release_1405303C0(&tTemp);
}
