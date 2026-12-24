struct sub_000000014099AC20_Entry
{
    int nValue;
    int nOther;
};

// 0x000000014099AC20
void sub_000000014099AC20(void* pThis, char* pData, unsigned short nIndex, int nAmount)
{
    (*(sub_000000014099AC20_Entry**)(pData + 0x10))[nIndex].nValue += nAmount;
}
