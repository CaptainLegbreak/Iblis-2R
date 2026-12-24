struct sub_0000000140A95E50_Entry
{
    int nKey;
    int nValue;
};

// 0x0000000140A95E50
int sub_0000000140A95E50(char* pThis, int nIndex)
{
    return (*(sub_0000000140A95E50_Entry**)(pThis + 0x50))[nIndex].nValue;
}
