#pragma pack(push, 1)
struct D2UnknownStrc
{
    int n0;                                 // 0x00
    unsigned short n4;                      // 0x04
    int n6;                                 // 0x06
};
#pragma pack(pop)

// 0x000000014012A5E0
D2UnknownStrc* sub_000000014012A5E0(D2UnknownStrc* pThis)
{
    pThis->n0 = 0x45;
    pThis->n4 = 0xFFFF;
    pThis->n6 = 1;
    return pThis;
}
