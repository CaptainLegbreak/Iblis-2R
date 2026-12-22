// The id of a node array, by value.
struct Id_141021E40
{
    unsigned int n;
};
struct Table_141021E40
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_141021E40* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_141021E40* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct D2Buffer141022C80Strc;
bool sub_00000001410291C0(D2Buffer141022C80Strc* pBuffer, Table_141021E40* pTable, void* pArg3, void* pArg4, void* pArg5, Id_141021E40 tId, void* pArg7, void* pArg8, bool bFlag);   // 0x00000001410291C0
void sub_0000000141022C80(D2Buffer141022C80Strc* pBuffer);   // 0x0000000141022C80

// Hands the id at an index of a complete node table on to the converter, or resets the buffer.
// 0x0000000141021E40
void sub_0000000141021E40(D2Buffer141022C80Strc* pBuffer, Table_141021E40* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex, void* pArg7, void* pArg8)
{
    Id_141021E40 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_00000001410291C0(pBuffer, pTable, pArg3, pArg4, pArg5, tId, pArg7, pArg8, false))
            sub_0000000141022C80(pBuffer);
    }
    else
        sub_0000000141022C80(pBuffer);
}
