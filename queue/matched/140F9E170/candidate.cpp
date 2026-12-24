// The id of a node array, by value.
struct Id_140F9E170
{
    unsigned int n;
};
struct Table_140F9E170
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_140F9E170* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_140F9E170* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Array_140F9FBE0;
bool sub_0000000140FA57E0(Array_140F9FBE0* pBuffer, Table_140F9E170* pTable, void* pArg3, void* pArg4, void* pArg5, Id_140F9E170 tId, void* pArg7, void* pArg8, bool bFlag);   // 0x0000000140FA57E0
void sub_0000000140F9FBE0(Array_140F9FBE0* pBuffer);   // 0x0000000140F9FBE0

// Hands the id at an index of a complete node table on to the converter with its flag set, or resets the buffer.
// 0x0000000140F9E170
void sub_0000000140F9E170(Array_140F9FBE0* pBuffer, Table_140F9E170* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex, void* pArg7, void* pArg8)
{
    Id_140F9E170 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000140FA57E0(pBuffer, pTable, pArg3, pArg4, pArg5, tId, pArg7, pArg8, true))
            sub_0000000140F9FBE0(pBuffer);
    }
    else
        sub_0000000140F9FBE0(pBuffer);
}
