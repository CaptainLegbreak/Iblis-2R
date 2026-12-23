#pragma strict_gs_check(on)
// Swaps two elements of a vector of small arrays through a temporary.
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
inline void Release_14059ECF0(Array_14057EA60* pArray)
{
    sub_00000001405A3410(reinterpret_cast<PointerArray_1405A3410*>(pArray));
}
inline void Assign_14059ECF0(Array_14057EA60* pThis, const Array_14057EA60* pOther)
{
    if (pThis != pOther)
    {
        Release_14059ECF0(pThis);
        sub_000000014057EA60(pThis, (Array_14057EA60*)pOther);
    }
}
struct Owner_14059ECF0
{
    char aUnk00[0x38];
    Array_14057EA60* pFirst;           // 0x38
    Array_14057EA60* pLast;            // 0x40
};
// 0x000000014059ECF0
void sub_000000014059ECF0(Owner_14059ECF0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Array_14057EA60* pFirst = &pThis->pFirst[nFirst];
    Array_14057EA60* pSecond = &pThis->pFirst[nSecond];
    Array_14057EA60 tTemp;
    sub_000000014057EA60(&tTemp, (Array_14057EA60*)pFirst);
    Assign_14059ECF0(pFirst, pSecond);
    Assign_14059ECF0(pSecond, &tTemp);
    Release_14059ECF0(&tTemp);
}
