// 0x000000014031A610
char* sub_000000014031A610(char* pThis)
{
    *(void**)(pThis + 0x10) = 0;
    *(void**)(pThis + 0x18) = 0;
    return pThis;
}
