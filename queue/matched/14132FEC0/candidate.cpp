// 0x000000014132FEC0
bool sub_000000014132FEC0(char* pThis)
{
    return (*(unsigned char*)(pThis + 0x30) & 7) == 7;
}
