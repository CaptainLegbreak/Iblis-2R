struct sub_0000000140B0FBE0_Entry
{
    int nKey;
    int nValue;
};

// 0x0000000140B0FBE0
int sub_0000000140B0FBE0(char* pThis, int nIndex)
{
    return (*(sub_0000000140B0FBE0_Entry**)(pThis + 0x50))[nIndex].nValue;
}
