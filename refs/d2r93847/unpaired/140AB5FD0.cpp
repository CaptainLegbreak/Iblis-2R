// Whether 0x140A4B470 reports a non-zero byte.

unsigned char sub_0000000140A4B470(void* pObject);   // 0x0000000140A4B470

// 0x0000000140AB5FD0
unsigned char sub_0000000140AB5FD0(void* pObject)
{
    return sub_0000000140A4B470(pObject) != 0;
}
