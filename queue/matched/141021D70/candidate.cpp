// The id of a node array, by value.
struct Id_141021D70
{
    unsigned int n;
};
struct Table_141021D70
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_141021D70* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_141021D70* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buffer_14101E390;
bool sub_0000000141028DE0(Buffer_14101E390* pBuffer, Table_141021D70* pTable, void* pFirst, void* pSecond, Id_141021D70 tId);   // 0x0000000141028DE0
void sub_0000000141024780(Buffer_14101E390* pBuffer);   // 0x0000000141024780

// Binds the id at an index of a complete node table, or resets the binder.
// 0x0000000141021D70
void sub_0000000141021D70(Buffer_14101E390* pBuffer, Table_141021D70* pTable, void* pFirst, void* pSecond, unsigned int nIndex)
{
    Id_141021D70 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141028DE0(pBuffer, pTable, pFirst, pSecond, tId))
            sub_0000000141024780(pBuffer);
    }
    else
        sub_0000000141024780(pBuffer);
}
