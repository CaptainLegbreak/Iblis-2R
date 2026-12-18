struct sub_00000001417E94D0_Self
{
    char _unk0x00[0x88];
    void* pValue;                                    // +0x88
};

void sub_00000001411C9790(int nValue);   // 0x00000001411C9790
void* sub_00000001411CDE20();   // 0x00000001411CDE20

// 0x00000001417E94D0
void sub_00000001417E94D0(sub_00000001417E94D0_Self* pSelf)
{
    sub_00000001411C9790(3);
    pSelf->pValue = sub_00000001411CDE20();
}
