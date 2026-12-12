// 0x00000001413FAB40
bool sub_00000001413FAB40(char* pThis)
{
    return (*(unsigned char*)(pThis + 0x30) & 3) == 3;
}
