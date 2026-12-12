// 0x000000014136E5A0
int sub_000000014136E5A0(char* pThis)
{
    int nOverride = *(int*)(pThis + 0xA0);
    return nOverride ? nOverride : *(int*)(pThis + 8);
}
