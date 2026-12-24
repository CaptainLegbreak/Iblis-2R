// The id of a node array, by value.
struct Id_140F9A9C0
{
    unsigned int n;
};
struct Table_140F9A9C0
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_140F9A9C0* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_140F9A9C0* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buffer_140F9A0C0;
bool sub_0000000140FA4100(Buffer_140F9A0C0* pBuffer, Table_140F9A9C0* pTable, void* pArg3, void* pArg4, void* pArg5, int n6, int n7, Id_140F9A9C0 tId, int p9);   // 0x0000000140FA4100
void sub_0000000140FA04B0(Buffer_140F9A0C0* pBuffer);   // 0x0000000140FA04B0

// Samples the id at an index of a complete node table into the buffer, or resets the buffer. The sixth, seventh and ninth
// arguments are never set in the image (link-time code generation dropped them): their values here are placeholders.
// 0x0000000140F9A9C0
void sub_0000000140F9A9C0(Buffer_140F9A0C0* pBuffer, Table_140F9A9C0* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex)
{
    Id_140F9A9C0 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000140FA4100(pBuffer, pTable, pArg3, pArg4, pArg5, 0, 0, tId, 0))
            sub_0000000140FA04B0(pBuffer);
    }
    else
        sub_0000000140FA04B0(pBuffer);
}
