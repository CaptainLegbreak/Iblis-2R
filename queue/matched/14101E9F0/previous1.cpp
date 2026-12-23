// The id of a node array, by value.
struct Id_14101E9F0
{
    unsigned int n;
};
struct Table_14101E9F0
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_14101E9F0* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_14101E9F0* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buf;
bool sub_0000000141027730(Buf* pBuffer, Table_14101E9F0* pTable, void* pArg3, void* pArg4, void* pArg5, int n6, int n7, Id_14101E9F0 tId, int p9);   // 0x0000000141027730
void sub_0000000141022850(Buf* pBuffer);   // 0x0000000141022850

// Samples the id at an index of a complete node table into the buffer, or resets the buffer. The sixth, seventh and ninth
// arguments are never set in the image (link-time code generation dropped them): their values here are placeholders.
// 0x000000014101E9F0
void sub_000000014101E9F0(Buf* pBuffer, Table_14101E9F0* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex)
{
    Id_14101E9F0 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141027730(pBuffer, pTable, pArg3, pArg4, pArg5, 1, 1, tId, 1))
            sub_0000000141022850(pBuffer);
    }
    else
        sub_0000000141022850(pBuffer);
}
