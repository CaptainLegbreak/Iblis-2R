// The id of a node array, by value.
struct Id_14101EA50
{
    unsigned int n;
};
struct Table_14101EA50
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_14101EA50* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_14101EA50* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct D2Buffer141022C80Strc;
bool sub_00000001410278F0(D2Buffer141022C80Strc* pBuffer, Table_14101EA50* pTable, void* pArg3, void* pArg4, void* pArg5, int n6, int n7, Id_14101EA50 tId, int p9);   // 0x00000001410278F0
void sub_0000000141022C80(D2Buffer141022C80Strc* pBuffer);   // 0x0000000141022C80

// Samples the id at an index of a complete node table into the buffer, or resets the buffer. The sixth, seventh and ninth
// arguments are never set in the image (link-time code generation dropped them): their values here are placeholders.
// 0x000000014101EA50
void sub_000000014101EA50(D2Buffer141022C80Strc* pBuffer, Table_14101EA50* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex)
{
    Id_14101EA50 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_00000001410278F0(pBuffer, pTable, pArg3, pArg4, pArg5, 0, 0, tId, 0))
            sub_0000000141022C80(pBuffer);
    }
    else
        sub_0000000141022C80(pBuffer);
}
