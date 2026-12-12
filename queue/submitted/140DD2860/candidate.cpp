// 0x0000000140DD2860
int sub_0000000140DD2860(char* pThis)
{
    int nResult = *(int*)(pThis + 0x184) - *(int*)(pThis + 0x190);
    *(bool*)(pThis + 0x44) = false;
    return nResult;
}
