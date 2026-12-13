// 0x0000000140B185B0
int sub_0000000140B185B0(char* pThis, int nValue)
{
    if (*(int*)(pThis + 0xC) == 0)
    {
        *(int*)(pThis + 0xC) = nValue;
    }
    return nValue;
}
