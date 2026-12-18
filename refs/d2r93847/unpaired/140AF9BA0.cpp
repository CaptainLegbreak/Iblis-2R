// Whether 0x140AB5FD0 reports a non-zero byte.

unsigned char sub_0000000140AB5FD0(void* pObject);   // 0x0000000140AB5FD0

// 0x0000000140AF9BA0
unsigned char sub_0000000140AF9BA0(void* pObject)
{
    return sub_0000000140AB5FD0(pObject) != 0;
}
