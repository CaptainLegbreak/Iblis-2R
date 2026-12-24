struct D2UnknownStrc
{
    char unk0x000[0x690];
    bool b690;                              // 0x690
    bool b691;                              // 0x691
};

// 0x0000000141450AD0
bool sub_0000000141450AD0(D2UnknownStrc* pThis)
{
    return !pThis->b691 && !pThis->b690;
}
