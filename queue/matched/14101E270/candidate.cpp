// The id of a node array, by value.
struct Id_14101E270
{
    unsigned int n;
};
struct Table_14101E270
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_14101E270* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_14101E270* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct StridedArray_141023910;
bool sub_0000000141023960(StridedArray_141023910* pBuffer, Table_14101E270* pTable, void* pArg3, void* pArg4, bool bFlag, Id_14101E270 tId, void* pArg6);   // 0x0000000141023960
void sub_0000000141023910(StridedArray_141023910* pBuffer);   // 0x0000000141023910

// Runs the handler for the id at an index of a complete node table; resets the buffer when the table is incomplete, the
// index is out of range or the handler fails.
// 0x000000014101E270
void sub_000000014101E270(StridedArray_141023910* pBuffer, Table_14101E270* pTable, void* pArg3, void* pArg4, unsigned int nIndex, void* pArg6)
{
    Id_14101E270 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141023960(pBuffer, pTable, pArg3, pArg4, false, tId, pArg6))
            sub_0000000141023910(pBuffer);
    }
    else
        sub_0000000141023910(pBuffer);
}
