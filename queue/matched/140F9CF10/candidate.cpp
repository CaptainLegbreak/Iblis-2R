// The id of a node array, by value.
struct Id_140F9CF10
{
    unsigned int n;
};
struct Table_140F9CF10
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_140F9CF10* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_140F9CF10* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buf;
bool sub_0000000140FA4970(Buf* pBuffer, Table_140F9CF10* pTable, void* pFirst, void* pSecond, Id_140F9CF10 tId);   // 0x0000000140FA4970
void sub_0000000140F9E580(Buf* pBuffer);   // 0x0000000140F9E580

// Binds the id at an index of a complete node table, or resets the binder.
// 0x0000000140F9CF10
void sub_0000000140F9CF10(Buf* pBuffer, Table_140F9CF10* pTable, void* pFirst, void* pSecond, unsigned int nIndex)
{
    Id_140F9CF10 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000140FA4970(pBuffer, pTable, pFirst, pSecond, tId))
            sub_0000000140F9E580(pBuffer);
    }
    else
        sub_0000000140F9E580(pBuffer);
}
