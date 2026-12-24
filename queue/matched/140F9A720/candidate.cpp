// The id of a node array, by value.
struct Id_140F9A720
{
    unsigned int n;
};
struct Table_140F9A720
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_140F9A720* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_140F9A720* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buf;
bool sub_0000000140FA3460(Buf* pBuffer, Table_140F9A720* pTable, void* pArg3, void* pArg4, void* pArg5, int n6, int n7, Id_140F9A720 tId, int p9);   // 0x0000000140FA3460
void sub_0000000140F9E580(Buf* pBuffer);   // 0x0000000140F9E580

// Samples the id at an index of a complete node table into the buffer, or resets the buffer. The sixth, seventh and ninth
// arguments are never set in the image (link-time code generation dropped them): their values here are placeholders.
// 0x0000000140F9A720
void sub_0000000140F9A720(Buf* pBuffer, Table_140F9A720* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex)
{
    Id_140F9A720 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000140FA3460(pBuffer, pTable, pArg3, pArg4, pArg5, 0, 0, tId, 0))
            sub_0000000140F9E580(pBuffer);
    }
    else
        sub_0000000140F9E580(pBuffer);
}
