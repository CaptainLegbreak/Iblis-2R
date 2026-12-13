// 0x0000000140F4A710
bool sub_0000000140F4A710(char* pThis)
{
    return *(volatile int*)(pThis + 0x23C) == 0 && *(volatile int*)(pThis + 0x144) == 0 && *(volatile int*)(pThis + 0x1BC) == 0;
}
