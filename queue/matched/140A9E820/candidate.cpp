// 0x0000000140A9E820
int sub_0000000140A9E820(char* pThis, int nValue)
{
    if (*(int*)(pThis + 0xC) == 0)
    {
        *(int*)(pThis + 0xC) = nValue;
    }
    return nValue;
}
