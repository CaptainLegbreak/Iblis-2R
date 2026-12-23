// The id of a node array, by value.
struct Id_14101EB10
{
    unsigned int n;
};
struct Table_14101EB10
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_14101EB10* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_14101EB10* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Buf1410234E0;
bool sub_0000000141027C70(Buf1410234E0* pBuffer, Table_14101EB10* pTable, void* pArg3, void* pArg4, void* pArg5, int n6, int n7, Id_14101EB10 tId, int p9);   // 0x0000000141027C70
void sub_00000001410234E0(Buf1410234E0* pBuffer);   // 0x00000001410234E0

// Samples the id at an index of a complete node table into the buffer, or resets the buffer. The sixth, seventh and ninth
// arguments are never set in the image (link-time code generation dropped them): their values here are placeholders.
// 0x000000014101EB10
void sub_000000014101EB10(Buf1410234E0* pBuffer, Table_14101EB10* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex)
{
    Id_14101EB10 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141027C70(pBuffer, pTable, pArg3, pArg4, pArg5, 0, 0, tId, 0))
            sub_00000001410234E0(pBuffer);
    }
    else
        sub_00000001410234E0(pBuffer);
}
