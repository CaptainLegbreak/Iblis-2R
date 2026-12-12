struct sub_0000000140A0D840_Entry
{
    int nKey;
    int nCount;
};

// 0x0000000140A0D840
void sub_0000000140A0D840(void* pThis, char* pTable, unsigned short nIndex, int nAmount)
{
    (*(sub_0000000140A0D840_Entry**)(pTable + 0x10))[nIndex].nCount += nAmount;
}
