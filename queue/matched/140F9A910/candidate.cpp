void sub_0000000140F9A930(void* pObject, bool bFlag);   // 0x0000000140F9A930
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001407EC940(void* pObject);   // 0x00000001407EC940
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140F9A910
void sub_0000000140F9A910(void* pObject)
{
    sub_0000000140F9A930(pObject, true);
    sub_00000001407EC940(pObject);
}
