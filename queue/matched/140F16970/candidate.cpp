void sub_0000000140F16B80(void* pObject, bool bFlag);   // 0x0000000140F16B80
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_000000014077B820(void* pObject);   // 0x000000014077B820
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140F16970
void sub_0000000140F16970(void* pObject)
{
    sub_0000000140F16B80(pObject, true);
    sub_000000014077B820(pObject);
}
