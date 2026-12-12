void sub_00000001407C3A90(void* p, unsigned long long nSize);   // 0x00000001407C3A90

struct sub_000000014136BCD0Strc
{
    void Free(void* p, unsigned long long nCount);
};

// 0x000000014136BCD0
void sub_000000014136BCD0Strc::Free(void* p, unsigned long long nCount)
{
    sub_00000001407C3A90(p, nCount * 32);
}
