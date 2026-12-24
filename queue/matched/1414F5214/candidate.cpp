void common_mktime(void* pArg, bool bFlag);   // 0x00000001414F4ED8
// iblis: differs only used here through its pointer-argument ABI

// 0x00000001414F5214
void sub_00000001414F5214(void* pArg)
{
    common_mktime(pArg, true);
}
