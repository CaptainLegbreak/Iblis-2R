// 0x0000000140D4E590
int sub_0000000140D4E590(char* pThis)
{
    int nResult = *(int*)(pThis + 0x184) - *(int*)(pThis + 0x190);
    *(bool*)(pThis + 0x44) = false;
    return nResult;
}
