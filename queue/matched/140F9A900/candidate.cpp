// The id of a node array, by value.
struct Id_140F9A900
{
    unsigned int n;
};
struct Table_140F9A900
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_140F9A900* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_140F9A900* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct Array_140F9FBE0;
bool sub_0000000140FA3D80(Array_140F9FBE0* pBuffer, Table_140F9A900* pTable, void* pArg3, void* pArg4, void* pArg5, int n6, int n7, Id_140F9A900 tId, int p9);   // 0x0000000140FA3D80
void sub_0000000140F9FBE0(Array_140F9FBE0* pBuffer);   // 0x0000000140F9FBE0

// Samples the id at an index of a complete node table into the buffer, or resets the buffer. The sixth, seventh and ninth
// arguments are never set in the image (link-time code generation dropped them): their values here are placeholders.
// 0x0000000140F9A900
void sub_0000000140F9A900(Array_140F9FBE0* pBuffer, Table_140F9A900* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex)
{
    Id_140F9A900 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000140FA3D80(pBuffer, pTable, pArg3, pArg4, pArg5, 0, 0, tId, 0))
            sub_0000000140F9FBE0(pBuffer);
    }
    else
        sub_0000000140F9FBE0(pBuffer);
}
