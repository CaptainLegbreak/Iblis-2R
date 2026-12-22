// The id of a node array, by value.
struct Id_141020600
{
    unsigned int n;
};
struct Table_141020600
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_141020600* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_141020600* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buf;
bool sub_00000001410288D0(Buf* pBuffer, Table_141020600* pTable, void* pFirst, void* pSecond, Id_141020600 tId);   // 0x00000001410288D0
void sub_0000000141022850(Buf* pBuffer);   // 0x0000000141022850

// Binds the id at an index of a complete node table, or resets the binder.
// 0x0000000141020600
void sub_0000000141020600(Buf* pBuffer, Table_141020600* pTable, void* pFirst, void* pSecond, unsigned int nIndex)
{
    Id_141020600 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_00000001410288D0(pBuffer, pTable, pFirst, pSecond, tId))
            sub_0000000141022850(pBuffer);
    }
    else
        sub_0000000141022850(pBuffer);
}
