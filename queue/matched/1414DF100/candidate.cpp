struct D2UnknownStrc
{
    char unk0x000[0x690];
    bool b690;                              // 0x690
    bool b691;                              // 0x691
};

// 0x00000001414DF100
bool sub_00000001414DF100(D2UnknownStrc* pThis)
{
    return !pThis->b691 && !pThis->b690;
}
