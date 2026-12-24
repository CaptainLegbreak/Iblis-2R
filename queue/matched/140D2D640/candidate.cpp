// Prepares a 0x18-stride table of 0x200 entries, then hands it on.
void sub_0000000140D32970(void* pTable, int nStart, int nCount, int nStride);   // 0x0000000140D32970
void sub_0000000140D10F80(void* pOwner, void* pTable);   // 0x0000000140D10F80

// 0x0000000140D2D640
void sub_0000000140D2D640(void* pOwner, void* pTable)
{
    sub_0000000140D32970(pTable, 0, 0x200, 0x18);
    sub_0000000140D10F80(pOwner, pTable);
}
