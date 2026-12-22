// The id of a node array, by value.
struct Id_141022440
{
    unsigned int n;
};
struct Table_141022440
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_141022440* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_141022440* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Array_141023EB0;
bool sub_0000000141029AB0(Array_141023EB0* pBuffer, Table_141022440* pTable, void* pArg3, void* pArg4, void* pArg5, Id_141022440 tId, void* pArg7, void* pArg8, bool bFlag);   // 0x0000000141029AB0
void sub_0000000141023EB0(Array_141023EB0* pBuffer);   // 0x0000000141023EB0

// Hands the id at an index of a complete node table on to the converter with its flag set, or resets the buffer.
// 0x0000000141022440
void sub_0000000141022440(Array_141023EB0* pBuffer, Table_141022440* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex, void* pArg7, void* pArg8)
{
    Id_141022440 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141029AB0(pBuffer, pTable, pArg3, pArg4, pArg5, tId, pArg7, pArg8, true))
            sub_0000000141023EB0(pBuffer);
    }
    else
        sub_0000000141023EB0(pBuffer);
}
