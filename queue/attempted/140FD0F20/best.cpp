struct Payload_0000000140FD0F20
{
    unsigned long long nValue;              // 0x00
    int nField_8;                           // 0x08
    int nField_C;                           // 0x0C
};

struct Variant_0000000140FD0F20
{
    unsigned long long nValue;              // 0x00
    int nField_8;                           // 0x08
    int nField_C;                           // 0x0C
    int nType;                              // 0x10

    Variant_0000000140FD0F20(const Variant_0000000140FD0F20& other);
    Variant_0000000140FD0F20(int nTypeIn)
    {
        nType = nTypeIn;
        nValue = 0;
        nField_8 = 0;
        nField_C = 0;
    }
    Variant_0000000140FD0F20(const Payload_0000000140FD0F20& tValue, int nTypeIn)
    {
        nType = nTypeIn;
        nValue = tValue.nValue;
        nField_8 = tValue.nField_8;
        nField_C = tValue.nField_C;
    }
};

void sub_0000000140FCC920(void* pTarget, int nArg2, void* pArg3, int nArg4, int nArg5, Variant_0000000140FD0F20 tValue, Variant_0000000140FD0F20 tDefault);   // 0x0000000140FCC920

// 0x0000000140FD0F20
void sub_0000000140FD0F20(const Payload_0000000140FD0F20* pThis, void* pTarget, void* pArg3)
{
    sub_0000000140FCC920(pTarget, 0, pArg3, 3, -1, Variant_0000000140FD0F20(*pThis, 0x20), Variant_0000000140FD0F20(0x21));
}
