void* sub_000000014066D900(void* pThis, unsigned __int64* pTypeId);   // 0x000000014066D900
void* sub_0000000140673A30(void* pThis, unsigned __int64* pTypeId);   // 0x0000000140673A30

// 0x000000014066D750
void* sub_000000014066D750(void* pThis, unsigned __int64* pTypeId)
{
    if (*pTypeId != 0x4AE067C6248B6042)
        return sub_0000000140673A30(pThis, pTypeId);
    return sub_000000014066D900(pThis, pTypeId);
}
