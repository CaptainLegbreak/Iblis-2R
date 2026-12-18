struct sub_0000000140AA3830_Value
{
    sub_0000000140AA3830_Value();

    void* pData0;
    void* pData1;
    void* pData2;
    void* pData3;
};

struct sub_0000000140AA3830_Self
{
    char _unk0x00[0x30];
    void* pTarget;                                   // +0x30
};

sub_0000000140AA3830_Value sub_000000014014FE50();   // 0x000000014014FE50
void sub_0000000140A73930(void* pTarget, const sub_0000000140AA3830_Value& tValue);   // 0x0000000140A73930

// 0x0000000140AA3830
void sub_0000000140AA3830(sub_0000000140AA3830_Self* pSelf)
{
    void* pTarget = pSelf->pTarget;
    sub_0000000140A73930(pTarget, sub_000000014014FE50());
}
