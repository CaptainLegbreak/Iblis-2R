// Whether 0x140AA10C0 reports a non-zero byte with 1 as its second argument.

unsigned char sub_0000000140AA10C0(void* pObject, int nValue);   // 0x0000000140AA10C0

// 0x0000000140AA0450
bool sub_0000000140AA0450(void* pObject)
{
    return sub_0000000140AA10C0(pObject, 1) != 0;
}
