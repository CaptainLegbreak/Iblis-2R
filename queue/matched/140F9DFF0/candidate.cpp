// The id of a node array, by value.
struct Id_140F9DFF0
{
    unsigned int n;
};
struct Table_140F9DFF0
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_140F9DFF0* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_140F9DFF0* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buf1410230B0;
bool sub_0000000140FA5160(Buf1410230B0* pBuffer, Table_140F9DFF0* pTable, void* pArg3, void* pArg4, void* pArg5, Id_140F9DFF0 tId, void* pArg7, void* pArg8, bool bFlag);   // 0x0000000140FA5160
void sub_0000000140F9EDE0(Buf1410230B0* pBuffer);   // 0x0000000140F9EDE0

// Hands the id at an index of a complete node table on to the converter with its flag set, or resets the buffer.
// 0x0000000140F9DFF0
void sub_0000000140F9DFF0(Buf1410230B0* pBuffer, Table_140F9DFF0* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex, void* pArg7, void* pArg8)
{
    Id_140F9DFF0 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000140FA5160(pBuffer, pTable, pArg3, pArg4, pArg5, tId, pArg7, pArg8, true))
            sub_0000000140F9EDE0(pBuffer);
    }
    else
        sub_0000000140F9EDE0(pBuffer);
}
