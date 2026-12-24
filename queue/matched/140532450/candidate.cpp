struct Element_140534B50;
struct Array_140534B50;
void sub_0000000140534B50(Array_140534B50* pArray);   // 0x0000000140534B50
struct SmallArray_140532380
{
    Element_140534B50* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x400];                    // 0x18

    SmallArray_140532380()
    {
        pData = reinterpret_cast<Element_140534B50*>(aInline);
        nCount = 0;
        nCapacity = 0x10;
        bNotOwned = 1;
    }
};
void sub_0000000140534BD0(SmallArray_140532380* pThis, const SmallArray_140532380* pOther);   // 0x0000000140534BD0
inline void Release_140532380(SmallArray_140532380* pArray)
{
    sub_0000000140534B50(reinterpret_cast<Array_140534B50*>(pArray));
}
inline void Assign_140532380(SmallArray_140532380* pThis, const SmallArray_140532380* pOther)
{
    if (pThis != pOther)
    {
        Release_140532380(pThis);
        sub_0000000140534BD0(pThis, pOther);
    }
}
struct Owner_140532380
{
    char aUnk00[0x38];
    SmallArray_140532380* pFirst;           // 0x38
    SmallArray_140532380* pLast;            // 0x40
};
// Swaps two entries of the vector of 0x418-byte small arrays through a temporary.
// 0x0000000140532450
void sub_0000000140532450(Owner_140532380* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    SmallArray_140532380* pA = &pThis->pFirst[nFirst];
    SmallArray_140532380* pB = &pThis->pFirst[nSecond];
    SmallArray_140532380 tTemp;
    sub_0000000140534BD0(&tTemp, pA);
    Assign_140532380(pA, pB);
    Assign_140532380(pB, &tTemp);
    Release_140532380(&tTemp);
}
