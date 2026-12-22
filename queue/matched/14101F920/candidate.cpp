// The id of a node array, by value.
struct Id_14101F920
{
    unsigned int n;
};
struct Table_14101F920
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_14101F920* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_14101F920* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buffer_14101F920;
bool sub_0000000141028590(Buffer_14101F920* pBuffer, Table_14101F920* pTable, void* pFirst, void* pSecond, Id_14101F920 tId);   // 0x0000000141028590
void sub_0000000141024780(Buffer_14101F920* pBuffer);   // 0x0000000141024780

// Binds the id at an index of a complete node table, or resets the binder.
// 0x000000014101F920
void sub_000000014101F920(Buffer_14101F920* pBuffer, Table_14101F920* pTable, void* pFirst, void* pSecond, unsigned int nIndex)
{
    Id_14101F920 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141028590(pBuffer, pTable, pFirst, pSecond, tId))
            sub_0000000141024780(pBuffer);
    }
    else
        sub_0000000141024780(pBuffer);
}
