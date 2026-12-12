// 0x00000001407BF660
char* sub_00000001407BF660(char* pThis)
{
    *(void**)pThis = nullptr;
    *(char*)(pThis + 0x8) = 0;
    return pThis;
}
