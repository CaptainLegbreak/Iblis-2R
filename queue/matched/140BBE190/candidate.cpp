// 0x0000000140BBE190
int sub_0000000140BBE190(char* pThis)
{
    int* pCount = (int*)(pThis + 0x3C);
    if (*pCount <= 0)
        return 0;
    return --*pCount;
}
