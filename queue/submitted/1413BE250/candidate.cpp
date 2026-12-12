// 0x00000001413BE250
bool sub_00000001413BE250(char* pThis)
{
    return (*(unsigned char*)(pThis + 0x30) & 7) == 7;
}
