// The id of a node array, by value.
struct Id_140F9CEC0
{
    unsigned int n;
};
struct Table_140F9CEC0
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_140F9CEC0* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_140F9CEC0* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buffer_140F9A0C0;
bool sub_0000000140FA47A0(Buffer_140F9A0C0* pBuffer, Table_140F9CEC0* pTable, void* pFirst, void* pSecond, Id_140F9CEC0 tId);   // 0x0000000140FA47A0
void sub_0000000140FA04B0(Buffer_140F9A0C0* pBuffer);   // 0x0000000140FA04B0

// Binds the id at an index of a complete node table, or resets the binder.
// 0x0000000140F9CEC0
void sub_0000000140F9CEC0(Buffer_140F9A0C0* pBuffer, Table_140F9CEC0* pTable, void* pFirst, void* pSecond, unsigned int nIndex)
{
    Id_140F9CEC0 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000140FA47A0(pBuffer, pTable, pFirst, pSecond, tId))
            sub_0000000140FA04B0(pBuffer);
    }
    else
        sub_0000000140FA04B0(pBuffer);
}
