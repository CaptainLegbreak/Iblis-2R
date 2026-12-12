// 0x000000014019F590
int sub_000000014019F590(char* pThis)
{
    if (*(char*)(pThis + 0x52))
    {
        return 0;
    }
    return *(int*)(pThis + 0x70);
}
