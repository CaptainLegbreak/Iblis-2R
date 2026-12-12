// 0x00000001407ECD90
bool sub_00000001407ECD90(char* pThis)
{
    *(unsigned short*)(pThis + 0x14) &= ~8;
    return true;
}
