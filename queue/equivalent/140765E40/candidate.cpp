struct D2UnknownStrc
{
    char unk0x00[0x28];
    void* p28;                              // 0x28
    char unk0x30[0x80 - 0x30];
    unsigned int dw80;                      // 0x80
    unsigned short w84;                     // 0x84
};

// 0x0000000140765E40
void sub_0000000140765E40(D2UnknownStrc* pThis)
{
    pThis->p28 = nullptr;
    pThis->dw80 = 0xFFFF0001;
    pThis->w84 = 0;
}
