int sub_00000001417BADE0(void* pHandler);   // 0x00000001417BADE0
void sub_000000014176A8F0(void* pHandler, int nValue);   // 0x000000014176A8F0

// 0x000000014176A0C0
void sub_000000014176A0C0(void* pHandler)
{
    sub_000000014176A8F0(pHandler, sub_00000001417BADE0(pHandler));
}
