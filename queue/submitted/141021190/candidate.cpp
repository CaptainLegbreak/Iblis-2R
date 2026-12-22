// The id of a node array, by value.
struct Id_141021190
{
    unsigned int n;
};
struct Table_141021190
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_141021190* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_141021190* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buffer_141021190;
bool sub_0000000141028A70(Buffer_141021190* pBuffer, Table_141021190* pTable, void* pFirst, void* pSecond, Id_141021190 tId);   // 0x0000000141028A70
void sub_0000000141024780(Buffer_141021190* pBuffer);   // 0x0000000141024780

// Binds the id at an index of a complete node table, or resets the binder.
// 0x0000000141021190
void sub_0000000141021190(Buffer_141021190* pBuffer, Table_141021190* pTable, void* pFirst, void* pSecond, unsigned int nIndex)
{
    Id_141021190 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141028A70(pBuffer, pTable, pFirst, pSecond, tId))
            sub_0000000141024780(pBuffer);
    }
    else
        sub_0000000141024780(pBuffer);
}
