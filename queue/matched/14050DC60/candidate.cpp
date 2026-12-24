void sub_00000001407DBB70(void* pData);   // 0x00000001407DBB70

// 0x000000014050DC60
void sub_000000014050DC60(void** ppData)
{
    if (*ppData)
    {
        sub_00000001407DBB70(*ppData);
    }
}
