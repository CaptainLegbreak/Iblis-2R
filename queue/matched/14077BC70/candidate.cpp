// 0x000000014077BC70
bool sub_000000014077BC70(char* pThis)
{
    *(unsigned short*)(pThis + 0x14) &= ~8;
    return true;
}
