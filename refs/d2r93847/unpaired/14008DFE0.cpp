void sub_000000014007E080(int nValue);   // 0x000000014007E080
void sub_00000001400B80E0(void* pObject);   // 0x00000001400B80E0

// 0x000000014008DFE0
void* sub_000000014008DFE0(void* pObject)
{
    sub_000000014007E080(1);
    sub_00000001400B80E0(pObject);
    return pObject;
}
