// 0x000000014143C100
char* sub_000000014143C100(char* pThis)
{
    return *(char**)(pThis + 0x88) + *(__int64*)(pThis + 0x68);
}
