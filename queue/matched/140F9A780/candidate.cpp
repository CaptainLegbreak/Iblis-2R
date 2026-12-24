// The id of a node array, by value.
struct Id_140F9A780
{
    unsigned int n;
};
struct Table_140F9A780
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_140F9A780* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_140F9A780* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct D2Buffer140F9E9B0Strc;
bool sub_0000000140FA3620(D2Buffer140F9E9B0Strc* pBuffer, Table_140F9A780* pTable, void* pArg3, void* pArg4, void* pArg5, int n6, int n7, Id_140F9A780 tId, int p9);   // 0x0000000140FA3620
void sub_0000000140F9E9B0(D2Buffer140F9E9B0Strc* pBuffer);   // 0x0000000140F9E9B0

// Samples the id at an index of a complete node table into the buffer, or resets the buffer. The sixth, seventh and ninth
// arguments are never set in the image (link-time code generation dropped them): their values here are placeholders.
// 0x0000000140F9A780
void sub_0000000140F9A780(D2Buffer140F9E9B0Strc* pBuffer, Table_140F9A780* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex)
{
    Id_140F9A780 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000140FA3620(pBuffer, pTable, pArg3, pArg4, pArg5, 0, 0, tId, 0))
            sub_0000000140F9E9B0(pBuffer);
    }
    else
        sub_0000000140F9E9B0(pBuffer);
}
