// D2Game server commands: sends command 0x0F for the third argument with the fourth and 0 through 0x140479CD0.

int sub_0000000140479CD0(void* pArg0, void* pArg1, unsigned char nCommand, int nValue, int nExtra);   // 0x0000000140479CD0

// 0x00000001404802C0
int sub_00000001404802C0(void* pArg0, void* pArg1, void* pArg2, int nValue)
{
    return sub_0000000140479CD0(pArg0, pArg2, 0x0F, nValue, 0);
}
