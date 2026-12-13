struct Payload_0000000140FD0B60
{
    unsigned long long nValue;              // 0x00
    int nField_8;                           // 0x08
    int nField_C;                           // 0x0C
};

struct Variant_0000000140FD0B60
{
    unsigned long long nValue;              // 0x00
    int nField_8;                           // 0x08
    int nField_C;                           // 0x0C
    int nType;                              // 0x10

    Variant_0000000140FD0B60(const Variant_0000000140FD0B60& other);
    Variant_0000000140FD0B60(int nTypeIn)
    {
        nType = nTypeIn;
        nValue = 0;
        nField_8 = 0;
        nField_C = 0;
    }
    Variant_0000000140FD0B60(const Payload_0000000140FD0B60& tValue, int nTypeIn)
    {
        nType = nTypeIn;
        nValue = tValue.nValue;
        nField_8 = tValue.nField_8;
        nField_C = tValue.nField_C;
    }
};

void sub_0000000140FCC920(void* pTarget, int nArg2, void* pArg3, int nArg4, int nArg5, Variant_0000000140FD0B60 tValue, Variant_0000000140FD0B60 tDefault);   // 0x0000000140FCC920

// 0x0000000140FD0B60
void sub_0000000140FD0B60(const Payload_0000000140FD0B60* pThis, void* pTarget, void* pArg3)
{
    sub_0000000140FCC920(pTarget, 0, pArg3, 2, -1, Variant_0000000140FD0B60(*pThis, 0x22), Variant_0000000140FD0B60(0x21));
}
