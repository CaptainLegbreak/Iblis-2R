// Removes the entry at an index from a vector of 0xB98-byte small arrays (sixteen 0xB8-byte elements inline) by
// moving the last entry into its place, then dropping the last entry.
struct Entry_0000000140085F80;
struct Array_0000000140085F80;
void sub_0000000140085F80(Array_0000000140085F80* pArray);   // 0x0000000140085F80
struct Array_14070EED0
{
    Entry_0000000140085F80* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0xB80];                    // 0x18

    Array_14070EED0()
    {
        pData = reinterpret_cast<Entry_0000000140085F80*>(aInline);
        nCount = 0;
        nCapacity = 0x10;
        bNotOwned = 1;
    }
};
void sub_000000014070EED0(Array_14070EED0* pThis, Array_14070EED0* pOther);   // 0x000000014070EED0
inline void Release_14070EAB0(Array_14070EED0* pArray)
{
    sub_0000000140085F80(reinterpret_cast<Array_0000000140085F80*>(pArray));
}
inline void Assign_14070EAB0(Array_14070EED0* pThis, const Array_14070EED0* pOther)
{
    if (pThis != pOther)
    {
        Release_14070EAB0(pThis);
        sub_000000014070EED0(pThis, (Array_14070EED0*)pOther);
    }
}
struct Owner_14070EAB0
{
    char aUnk00[0x38];
    Array_14070EED0* pFirst;           // 0x38
    Array_14070EED0* pLast;            // 0x40
};
// 0x000000014070EAB0
void sub_000000014070EAB0(Owner_14070EAB0* pThis, unsigned long long nIndex)
{
    Array_14070EED0 tLast;
    sub_000000014070EED0(&tLast, (Array_14070EED0*)(pThis->pLast - 1));
    Assign_14070EAB0(&pThis->pFirst[nIndex], &tLast);
    Release_14070EAB0(pThis->pLast - 1);
    --pThis->pLast;
    Release_14070EAB0(&tLast);
}
