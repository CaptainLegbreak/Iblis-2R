// Removes the entry at an index from a vector of 0xB98-byte small arrays (sixteen 0xB8-byte elements inline) by
// moving the last entry into its place, then dropping the last entry.
struct Entry_0000000140077270;
struct Array_0000000140077270;
void sub_0000000140077270(Array_0000000140077270* pArray);   // 0x0000000140077270
struct Array_14069F1D0
{
    Entry_0000000140077270* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0xB80];                    // 0x18

    Array_14069F1D0()
    {
        pData = reinterpret_cast<Entry_0000000140077270*>(aInline);
        nCount = 0;
        nCapacity = 0x10;
        bNotOwned = 1;
    }
};
void sub_000000014069F1D0(Array_14069F1D0* pThis, Array_14069F1D0* pOther);   // 0x000000014069F1D0
inline void Release_14069EDB0(Array_14069F1D0* pArray)
{
    sub_0000000140077270(reinterpret_cast<Array_0000000140077270*>(pArray));
}
inline void Assign_14069EDB0(Array_14069F1D0* pThis, const Array_14069F1D0* pOther)
{
    if (pThis != pOther)
    {
        Release_14069EDB0(pThis);
        sub_000000014069F1D0(pThis, (Array_14069F1D0*)pOther);
    }
}
struct Owner_14069EDB0
{
    char aUnk00[0x38];
    Array_14069F1D0* pFirst;           // 0x38
    Array_14069F1D0* pLast;            // 0x40
};
// 0x000000014069EDB0
void sub_000000014069EDB0(Owner_14069EDB0* pThis, unsigned long long nIndex)
{
    Array_14069F1D0 tLast;
    sub_000000014069F1D0(&tLast, (Array_14069F1D0*)(pThis->pLast - 1));
    Assign_14069EDB0(&pThis->pFirst[nIndex], &tLast);
    Release_14069EDB0(pThis->pLast - 1);
    --pThis->pLast;
    Release_14069EDB0(&tLast);
}
