// 0x00000001402D9190
char* sub_00000001402D9190(char* pThis)
{
    *(int*)pThis = 0;
    *(char*)(pThis + 0x4) = 0;
    return pThis;
}
