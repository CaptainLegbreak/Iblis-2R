// The id of a node array, by value.
struct Id_1410211E0
{
    unsigned int n;
};
struct Table_1410211E0
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_1410211E0* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_1410211E0* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buf;
bool sub_0000000141028C40(Buf* pBuffer, Table_1410211E0* pTable, void* pFirst, void* pSecond, Id_1410211E0 tId);   // 0x0000000141028C40
void sub_0000000141022850(Buf* pBuffer);   // 0x0000000141022850

// Binds the id at an index of a complete node table, or resets the binder.
// 0x00000001410211E0
void sub_00000001410211E0(Buf* pBuffer, Table_1410211E0* pTable, void* pFirst, void* pSecond, unsigned int nIndex)
{
    Id_1410211E0 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141028C40(pBuffer, pTable, pFirst, pSecond, tId))
            sub_0000000141022850(pBuffer);
    }
    else
        sub_0000000141022850(pBuffer);
}
