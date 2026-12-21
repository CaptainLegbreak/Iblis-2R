void sub_0000000140FAEA70(void* pObject);   // 0x0000000140FAEA70
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001407EC940(void* pObject);   // 0x00000001407EC940
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140FAEA00
bool sub_0000000140FAEA00(void* pObject)
{
    sub_0000000140FAEA70(pObject);
    sub_00000001407EC940(pObject);
    return true;
}
