// D2Game server commands: sends command 0 with the third argument and 0 through 0x140479CD0.

int sub_0000000140479CD0(void* pArg0, void* pArg1, unsigned char nCommand, int nValue, int nExtra);   // 0x0000000140479CD0

// 0x0000000140480010
int sub_0000000140480010(void* pArg0, void* pArg1, int nValue)
{
    return sub_0000000140479CD0(pArg0, pArg1, 0, nValue, 0);
}
