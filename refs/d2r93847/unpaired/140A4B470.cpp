// Whether 0x140A74350 reports a non-zero byte.

unsigned char sub_0000000140A74350(void* pObject);   // 0x0000000140A74350

// 0x0000000140A4B470
unsigned char sub_0000000140A4B470(void* pObject)
{
    return sub_0000000140A74350(pObject) != 0;
}
