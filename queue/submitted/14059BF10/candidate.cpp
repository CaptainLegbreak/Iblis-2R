struct D2Inner14059BF10Strc
{
    int nId;                            // 0x00
};

void sub_0000000140840C20(int nId);   // 0x0000000140840C20

// 0x000000014059BF10
void sub_000000014059BF10(D2Inner14059BF10Strc** ppInner)
{
    if (*ppInner)
    {
        sub_0000000140840C20((*ppInner)->nId);
    }
}
