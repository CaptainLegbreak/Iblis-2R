struct sub_0000000140A0D830_Entry
{
    int nValue;
    int nOther;
};

// 0x0000000140A0D830
void sub_0000000140A0D830(void* pThis, char* pData, unsigned short nIndex, int nAmount)
{
    (*(sub_0000000140A0D830_Entry**)(pData + 0x10))[nIndex].nValue += nAmount;
}
