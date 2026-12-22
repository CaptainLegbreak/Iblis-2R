// The id of a node array, by value.
struct Id_141022540
{
    unsigned int n;
};
struct Table_141022540
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_141022540* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_141022540* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buffer_141022540;
bool sub_0000000141029F80(Buffer_141022540* pBuffer, Table_141022540* pTable, void* pArg3, void* pArg4, void* pArg5, Id_141022540 tId, void* pArg7, void* pArg8, bool bFlag);   // 0x0000000141029F80
void sub_0000000141024780(Buffer_141022540* pBuffer);   // 0x0000000141024780

// Hands the id at an index of a complete node table on to the converter with its flag set, or resets the buffer.
// 0x0000000141022540
void sub_0000000141022540(Buffer_141022540* pBuffer, Table_141022540* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex, void* pArg7, void* pArg8)
{
    Id_141022540 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141029F80(pBuffer, pTable, pArg3, pArg4, pArg5, tId, pArg7, pArg8, true))
            sub_0000000141024780(pBuffer);
    }
    else
        sub_0000000141024780(pBuffer);
}
