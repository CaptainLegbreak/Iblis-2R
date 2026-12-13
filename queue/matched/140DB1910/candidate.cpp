// Prepares a 0x18-stride table of 0x200 entries, then hands it on.
void sub_0000000140DB6C40(void* pTable, int nStart, int nCount, int nStride);   // 0x0000000140DB6C40
void sub_0000000140D95250(void* pOwner, void* pTable);   // 0x0000000140D95250

// 0x0000000140DB1910
void sub_0000000140DB1910(void* pOwner, void* pTable)
{
    sub_0000000140DB6C40(pTable, 0, 0x200, 0x18);
    sub_0000000140D95250(pOwner, pTable);
}
