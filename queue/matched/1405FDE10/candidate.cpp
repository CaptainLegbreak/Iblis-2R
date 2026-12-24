void* sub_00000001405FDFC0(void* pThis, unsigned __int64* pTypeId);   // 0x00000001405FDFC0
void* sub_0000000140604180(void* pThis, unsigned __int64* pTypeId);   // 0x0000000140604180

// 0x00000001405FDE10
void* sub_00000001405FDE10(void* pThis, unsigned __int64* pTypeId)
{
    if (*pTypeId != 0x4AE067C6248B6042)
        return sub_0000000140604180(pThis, pTypeId);
    return sub_00000001405FDFC0(pThis, pTypeId);
}
