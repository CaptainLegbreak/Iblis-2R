struct Result_140A3E900
{
    unsigned short nCode;   // 0x00
    int nValue;             // 0x04

    Result_140A3E900(unsigned short nNewCode, int nNewValue) : nCode(nNewCode), nValue(nNewValue) {}
};

struct Variant_140A3E900
{
    unsigned char nKind;    // 0x00
};

class Handler_140A3E900
{
public:
    Result_140A3E900 sub_0000000140A3E900(const Variant_140A3E900* pVariant);
    Result_140A3E900 sub_0000000140A3E950(const Variant_140A3E900* pVariant);   // 0x0000000140A3E950
    Result_140A3E900 sub_0000000140A422A0(const Variant_140A3E900* pVariant);   // 0x0000000140A422A0
};

// Dispatches on the variant's kind; other kinds give code 1.
// 0x0000000140A3E900
Result_140A3E900 Handler_140A3E900::sub_0000000140A3E900(const Variant_140A3E900* pVariant)
{
    if (pVariant->nKind == 0)
        return sub_0000000140A3E950(pVariant);
    if (pVariant->nKind == 1)
        return sub_0000000140A422A0(pVariant);
    return Result_140A3E900(1, 0);
}
