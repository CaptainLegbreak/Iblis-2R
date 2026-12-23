// The id of a node array, by value.
struct Id_14101EBD0
{
    unsigned int n;
};
struct Table_14101EBD0
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_14101EBD0* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_14101EBD0* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Array_141023EB0;
bool sub_0000000141028050(Array_141023EB0* pBuffer, Table_14101EBD0* pTable, void* pArg3, void* pArg4, void* pArg5, int n6, int n7, Id_14101EBD0 tId, int p9);   // 0x0000000141028050
void sub_0000000141023EB0(Array_141023EB0* pBuffer);   // 0x0000000141023EB0

// Samples the id at an index of a complete node table into the buffer, or resets the buffer. The sixth, seventh and ninth
// arguments are never set in the image (link-time code generation dropped them): their values here are placeholders.
// 0x000000014101EBD0
void sub_000000014101EBD0(Array_141023EB0* pBuffer, Table_14101EBD0* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex)
{
    Id_14101EBD0 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141028050(pBuffer, pTable, pArg3, pArg4, pArg5, 0, 0, tId, 0))
            sub_0000000141023EB0(pBuffer);
    }
    else
        sub_0000000141023EB0(pBuffer);
}
