// The id of a node array, by value.
struct Id_140F9A8A0
{
    unsigned int n;
};
struct Table_140F9A8A0
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_140F9A8A0* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_140F9A8A0* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct StridedArray_140F9F640;
bool sub_0000000140FA3B60(StridedArray_140F9F640* pBuffer, Table_140F9A8A0* pTable, void* pArg3, void* pArg4, void* pArg5, int n6, int n7, Id_140F9A8A0 tId, int p9);   // 0x0000000140FA3B60
void sub_0000000140F9F640(StridedArray_140F9F640* pBuffer);   // 0x0000000140F9F640

// Samples the id at an index of a complete node table into the buffer, or resets the buffer. The sixth, seventh and ninth
// arguments are never set in the image (link-time code generation dropped them): their values here are placeholders.
// 0x0000000140F9A8A0
void sub_0000000140F9A8A0(StridedArray_140F9F640* pBuffer, Table_140F9A8A0* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex)
{
    Id_140F9A8A0 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000140FA3B60(pBuffer, pTable, pArg3, pArg4, pArg5, 0, 0, tId, 0))
            sub_0000000140F9F640(pBuffer);
    }
    else
        sub_0000000140F9F640(pBuffer);
}
