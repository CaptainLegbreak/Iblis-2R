// The id of a node array, by value.
struct Id_141021F40
{
    unsigned int n;
};
struct Table_141021F40
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_141021F40* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_141021F40* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buf1410234E0;
bool sub_0000000141029640(Buf1410234E0* pBuffer, Table_141021F40* pTable, void* pArg3, void* pArg4, void* pArg5, Id_141021F40 tId, void* pArg7, void* pArg8, bool bFlag);   // 0x0000000141029640
void sub_00000001410234E0(Buf1410234E0* pBuffer);   // 0x00000001410234E0

// Hands the id at an index of a complete node table on to the converter, or resets the buffer.
// 0x0000000141021F40
void sub_0000000141021F40(Buf1410234E0* pBuffer, Table_141021F40* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex, void* pArg7, void* pArg8)
{
    Id_141021F40 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141029640(pBuffer, pTable, pArg3, pArg4, pArg5, tId, pArg7, pArg8, false))
            sub_00000001410234E0(pBuffer);
    }
    else
        sub_00000001410234E0(pBuffer);
}
