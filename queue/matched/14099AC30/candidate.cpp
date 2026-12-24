struct sub_000000014099AC30_Entry
{
    int nKey;
    int nCount;
};

// 0x000000014099AC30
void sub_000000014099AC30(void* pThis, char* pTable, unsigned short nIndex, int nAmount)
{
    (*(sub_000000014099AC30_Entry**)(pTable + 0x10))[nIndex].nCount += nAmount;
}
