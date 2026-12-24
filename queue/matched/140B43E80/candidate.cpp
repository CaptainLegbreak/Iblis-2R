// 0x0000000140B43E80
int sub_0000000140B43E80(char* pThis)
{
    int* pCount = (int*)(pThis + 0x3C);
    if (*pCount <= 0)
        return 0;
    return --*pCount;
}
