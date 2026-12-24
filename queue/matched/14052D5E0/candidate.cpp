struct D2Inner14052D5E0Strc
{
    int nId;                            // 0x00
};

void sub_00000001407CFAC0(int nId);   // 0x00000001407CFAC0

// 0x000000014052D5E0
void sub_000000014052D5E0(D2Inner14052D5E0Strc** ppInner)
{
    if (*ppInner)
    {
        sub_00000001407CFAC0((*ppInner)->nId);
    }
}
