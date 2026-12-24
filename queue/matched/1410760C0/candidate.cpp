void sub_00000001410760D0(char* pThis, int nValue);   // 0x00000001410760D0

// 0x00000001410760C0
void sub_00000001410760C0(char* pThis)
{
    sub_00000001410760D0(pThis, *(int*)(*(char**)(pThis + 8) + 0xAC));
}
