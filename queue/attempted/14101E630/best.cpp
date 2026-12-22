// The id of a node array, by value.
struct Id_14101E630
{
    unsigned int n;
};
struct Table_14101E630
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_14101E630* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_14101E630* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buf1410234E0;
bool sub_0000000141025BA0(Buf1410234E0* pBuffer, Table_14101E630* pTable, void* pArg3, void* pArg4, int nArg5, int nFirst, int nLast, int nUnused, Id_14101E630 tId, void* pArg10);   // 0x0000000141025BA0
void sub_00000001410234E0(Buf1410234E0* pBuffer);   // 0x00000001410234E0

template <typename T>
__forceinline const T& Min(const T& a, const T& b)
{
    return b < a ? b : a;
}

template <typename T>
__forceinline const T& Max(const T& a, const T& b)
{
    return a < b ? b : a;
}

// Runs the range handler (bounds put in order and clamped at 0) for the id at an index of a complete node table; resets
// the buffer when the table is incomplete, the index is out of range or the handler fails.
// 0x000000014101E630
void sub_000000014101E630(Buf1410234E0* pBuffer, Table_14101E630* pTable, void* pArg3, void* pArg4, int nArg5, int nA, int nB, unsigned int nIndex, void* pArg9)
{
    Id_14101E630 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        int nZero = 0;
        int nFirst = Max(Min(nA, nB), nZero);
        int nLast = Max(Max(nB, nA), nZero);
        if (!sub_0000000141025BA0(pBuffer, pTable, pArg3, pArg4, nArg5, nFirst, nLast, 0, tId, pArg9))
            sub_00000001410234E0(pBuffer);
    }
    else
        sub_00000001410234E0(pBuffer);
}
