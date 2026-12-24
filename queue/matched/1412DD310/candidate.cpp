void sub_0000000140752EC0(void* p, unsigned long long nSize);   // 0x0000000140752EC0

struct sub_00000001412DD310Strc
{
    void Free(void* p, unsigned long long nCount);
};

// 0x00000001412DD310
void sub_00000001412DD310Strc::Free(void* p, unsigned long long nCount)
{
    sub_0000000140752EC0(p, nCount * 32);
}
