// Removes the entry at an index from a vector of 0x418-byte small arrays (sixteen 0x40-byte elements inline) by
// moving the last entry into its place, then dropping the last entry.
struct Element_14057E370;
struct PointerArray_14057E370;
void sub_000000014057E370(PointerArray_14057E370* pArray);   // 0x000000014057E370
struct SmallArray_140578890
{
    Element_14057E370* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x80];                    // 0x18

    SmallArray_140578890()
    {
        pData = reinterpret_cast<Element_14057E370*>(aInline);
        nCount = 0;
        nCapacity = 0x10;
        bNotOwned = 1;
    }
};
struct SmallArray_140839220;
void sub_000000014057EA60(SmallArray_140839220* pThis, const SmallArray_140839220* pOther);   // 0x000000014057EA60
inline void Release_140578890(SmallArray_140578890* pArray)
{
    sub_000000014057E370(reinterpret_cast<PointerArray_14057E370*>(pArray));
}
inline void Assign_140578890(SmallArray_140578890* pThis, const SmallArray_140578890* pOther)
{
    if (pThis != pOther)
    {
        Release_140578890(pThis);
        sub_000000014057EA60(reinterpret_cast<SmallArray_140839220*>(pThis), reinterpret_cast<const SmallArray_140839220*>(pOther));
    }
}
struct Owner_140578890
{
    char aUnk00[0x38];
    SmallArray_140578890* pFirst;           // 0x38
    SmallArray_140578890* pLast;            // 0x40
};
// 0x0000000140578890
void sub_0000000140578890(Owner_140578890* pThis, unsigned long long nIndex)
{
    SmallArray_140578890 tLast;
    sub_000000014057EA60(reinterpret_cast<SmallArray_140839220*>(&tLast), reinterpret_cast<const SmallArray_140839220*>(pThis->pLast - 1));
    Assign_140578890(&pThis->pFirst[nIndex], &tLast);
    Release_140578890(pThis->pLast - 1);
    --pThis->pLast;
    Release_140578890(&tLast);
}
