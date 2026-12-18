struct D2RLoadingStrc
{
    char _unk0x00[0x1C8];
    bool bActive1C8;                                 // +0x1C8
};

void sub_000000014156B470(D2RLoadingStrc* pLoading);   // 0x000000014156B470
void sub_0000000140856C70(D2RLoadingStrc* p);   // 0x0000000140856C70

// 0x000000014156C240
void sub_000000014156C240(D2RLoadingStrc* pLoading)
{
    if (pLoading->bActive1C8)
    {
        sub_000000014156B470(pLoading);
    }

    sub_0000000140856C70(pLoading);
}
