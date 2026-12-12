struct D2UnknownStrc
{
    char unk0x000[0x418];
    int n418;                              // 0x418
    char unk0x41C[0x4AC - 0x41C];
    int n4AC;                              // 0x4AC
};

// 0x0000000140931BF0
bool sub_0000000140931BF0(D2UnknownStrc* pThis)
{
    return !pThis->n4AC || !pThis->n418;
}
