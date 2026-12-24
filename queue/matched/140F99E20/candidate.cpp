// The id of a node array, by value.
struct Id_140F99E20
{
    unsigned int n;
};
struct Table_140F99E20
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_140F99E20* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_140F99E20* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buf;
bool sub_0000000140F9E5B0(Buf* pBuffer, Table_140F99E20* pTable, void* pArg3, void* pArg4, bool bFlag, Id_140F99E20 tId, void* pArg6);   // 0x0000000140F9E5B0
void sub_0000000140F9E580(Buf* pBuffer);   // 0x0000000140F9E580

// Runs the handler for the id at an index of a complete node table; resets the buffer when the table is incomplete, the
// index is out of range or the handler fails.
// 0x0000000140F99E20
void sub_0000000140F99E20(Buf* pBuffer, Table_140F99E20* pTable, void* pArg3, void* pArg4, unsigned int nIndex, void* pArg6)
{
    Id_140F99E20 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000140F9E5B0(pBuffer, pTable, pArg3, pArg4, false, tId, pArg6))
            sub_0000000140F9E580(pBuffer);
    }
    else
        sub_0000000140F9E580(pBuffer);
}
