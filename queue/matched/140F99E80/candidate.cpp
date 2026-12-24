// The id of a node array, by value.
struct Id_140F99E80
{
    unsigned int n;
};
struct Table_140F99E80
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_140F99E80* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_140F99E80* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct D2Buffer140F9E9B0Strc;
bool sub_0000000140F9E9E0(D2Buffer140F9E9B0Strc* pBuffer, Table_140F99E80* pTable, void* pArg3, void* pArg4, bool bFlag, Id_140F99E80 tId, void* pArg6);   // 0x0000000140F9E9E0
void sub_0000000140F9E9B0(D2Buffer140F9E9B0Strc* pBuffer);   // 0x0000000140F9E9B0

// Runs the handler for the id at an index of a complete node table; resets the buffer when the table is incomplete, the
// index is out of range or the handler fails.
// 0x0000000140F99E80
void sub_0000000140F99E80(D2Buffer140F9E9B0Strc* pBuffer, Table_140F99E80* pTable, void* pArg3, void* pArg4, unsigned int nIndex, void* pArg6)
{
    Id_140F99E80 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000140F9E9E0(pBuffer, pTable, pArg3, pArg4, false, tId, pArg6))
            sub_0000000140F9E9B0(pBuffer);
    }
    else
        sub_0000000140F9E9B0(pBuffer);
}
