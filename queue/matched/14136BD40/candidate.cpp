// 0x000000014136BD40
bool sub_000000014136BD40(char* pThis)
{
    return (*(unsigned char*)(pThis + 0x30) & 3) == 3;
}
