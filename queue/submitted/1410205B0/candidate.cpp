// The id of a node array, by value.
struct Id_1410205B0
{
    unsigned int n;
};
struct Table_1410205B0
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_1410205B0* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_1410205B0* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buffer_1410205B0;
bool sub_0000000141028730(Buffer_1410205B0* pBuffer, Table_1410205B0* pTable, void* pFirst, void* pSecond, Id_1410205B0 tId);   // 0x0000000141028730
void sub_0000000141024780(Buffer_1410205B0* pBuffer);   // 0x0000000141024780

// Binds the id at an index of a complete node table, or resets the binder.
// 0x00000001410205B0
void sub_00000001410205B0(Buffer_1410205B0* pBuffer, Table_1410205B0* pTable, void* pFirst, void* pSecond, unsigned int nIndex)
{
    Id_1410205B0 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141028730(pBuffer, pTable, pFirst, pSecond, tId))
            sub_0000000141024780(pBuffer);
    }
    else
        sub_0000000141024780(pBuffer);
}
