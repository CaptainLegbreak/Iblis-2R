// The id of a node array, by value.
struct Id_14101E390
{
    unsigned int n;
};
struct Table_14101E390
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_14101E390* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_14101E390* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buffer_14101E390;
bool sub_00000001410247D0(Buffer_14101E390* pBuffer, Table_14101E390* pTable, void* pArg3, void* pArg4, bool bFlag, Id_14101E390 tId, void* pArg6);   // 0x00000001410247D0
void sub_0000000141024780(Buffer_14101E390* pBuffer);   // 0x0000000141024780

// Runs the handler for the id at an index of a complete node table; resets the buffer when the table is incomplete, the
// index is out of range or the handler fails.
// 0x000000014101E390
void sub_000000014101E390(Buffer_14101E390* pBuffer, Table_14101E390* pTable, void* pArg3, void* pArg4, unsigned int nIndex, void* pArg6)
{
    Id_14101E390 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_00000001410247D0(pBuffer, pTable, pArg3, pArg4, false, tId, pArg6))
            sub_0000000141024780(pBuffer);
    }
    else
        sub_0000000141024780(pBuffer);
}
