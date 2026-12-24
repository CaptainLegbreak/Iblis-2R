void sub_000000014122D680(unsigned int nChannel);   // 0x000000014122D680
void sub_000000014122C750(unsigned int nChannel);   // 0x000000014122C750
void sub_000000014122CA70(int nId);   // 0x000000014122CA70
void sub_000000014122D950(unsigned int nChannel);   // 0x000000014122D950

// 0x00000001410808F0
void sub_00000001410808F0(void* pThis, int nId)
{
    sub_000000014122D680(nId);
    sub_000000014122C750(nId);
    sub_000000014122CA70(nId);
    sub_000000014122D950(nId);
}
