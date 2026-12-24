// Removes the entry at an index from a vector of 0x418-byte small arrays (sixteen 0x40-byte elements inline) by
// moving the last entry into its place, then dropping the last entry.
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
// 0x0000000140532380
void sub_0000000140532380(Owner_140532380* pThis, unsigned long long nIndex)
{
    SmallArray_140532380 tLast;
    sub_0000000140534BD0(&tLast, pThis->pLast - 1);
    Assign_140532380(&pThis->pFirst[nIndex], &tLast);
    Release_140532380(pThis->pLast - 1);
    --pThis->pLast;
    Release_140532380(&tLast);
}
