// The id of a node array, by value.
struct Id_1410223C0
{
    unsigned int n;
};
struct Table_1410223C0
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    Id_1410223C0* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18

    bool Find(unsigned int nIndex, Id_1410223C0* pId) const
    {
        if (!pKeys || !pNames || nIndex >= nCount)
            return false;
        *pId = pValues[nIndex];
        return true;
    }
};
struct StridedArray_141023910;
bool sub_0000000141029850(StridedArray_141023910* pBuffer, Table_1410223C0* pTable, void* pArg3, void* pArg4, void* pArg5, Id_1410223C0 tId, void* pArg7, void* pArg8, bool bFlag);   // 0x0000000141029850
void sub_0000000141023910(StridedArray_141023910* pBuffer);   // 0x0000000141023910

// Hands the id at an index of a complete node table on to the converter with its flag set, or resets the buffer.
// 0x00000001410223C0
void sub_00000001410223C0(StridedArray_141023910* pBuffer, Table_1410223C0* pTable, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex, void* pArg7, void* pArg8)
{
    Id_1410223C0 tId;
    if (pTable && pTable->Find(nIndex, &tId))
    {
        if (!sub_0000000141029850(pBuffer, pTable, pArg3, pArg4, pArg5, tId, pArg7, pArg8, true))
            sub_0000000141023910(pBuffer);
    }
    else
        sub_0000000141023910(pBuffer);
}
