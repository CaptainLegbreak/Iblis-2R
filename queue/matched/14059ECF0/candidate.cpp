#pragma strict_gs_check(on)
// Swaps two elements of a vector of small arrays through a temporary.
struct SmallArray_140839220
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    void* aInline[3];                       // 0x18

    SmallArray_140839220()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 3;
        bNotOwned = 1;
    }
};
void sub_000000014057EA60(SmallArray_140839220* pThis, const SmallArray_140839220* pOther);   // 0x000000014057EA60
struct PointerArray_1405A3410;
void sub_00000001405A3410(PointerArray_1405A3410* pArray);   // 0x00000001405A3410
inline void Release_14059ECF0(SmallArray_140839220* pArray)
{
    sub_00000001405A3410(reinterpret_cast<PointerArray_1405A3410*>(pArray));
}
inline void Assign_14059ECF0(SmallArray_140839220* pThis, const SmallArray_140839220* pOther)
{
    if (pThis != pOther)
    {
        Release_14059ECF0(pThis);
        sub_000000014057EA60(pThis, pOther);
    }
}
struct Owner_14059ECF0
{
    char aUnk00[0x38];
    SmallArray_140839220* pFirst;           // 0x38
    SmallArray_140839220* pLast;            // 0x40
};
// 0x000000014059ECF0
void sub_000000014059ECF0(Owner_14059ECF0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    SmallArray_140839220* pFirst = &pThis->pFirst[nFirst];
    SmallArray_140839220* pSecond = &pThis->pFirst[nSecond];
    SmallArray_140839220 tTemp;
    sub_000000014057EA60(&tTemp, pFirst);
    Assign_14059ECF0(pFirst, pSecond);
    Assign_14059ECF0(pSecond, &tTemp);
    Release_14059ECF0(&tTemp);
}
