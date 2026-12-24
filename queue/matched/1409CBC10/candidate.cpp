struct Result_1409CBC10
{
    bool bFailed;           // 0x00
    bool bOther;            // 0x01
    int nValue;             // 0x04

    Result_1409CBC10(bool bNewFailed, bool bNewOther, int nNewValue) : bFailed(bNewFailed), bOther(bNewOther), nValue(nNewValue) {}
};

struct Variant_1409CBC10
{
    unsigned char nKind;    // 0x00
};

class Handler_1409CBC10
{
public:
    Result_1409CBC10 sub_00000001409CBC10(const Variant_1409CBC10* pVariant);
    Result_1409CBC10 sub_00000001409CBC60(const Variant_1409CBC10* pVariant);   // 0x00000001409CBC60
    Result_1409CBC10 sub_00000001409CF5B0(const Variant_1409CBC10* pVariant);   // 0x00000001409CF5B0
};

// Dispatches on the variant's kind; other kinds fail.
// 0x00000001409CBC10
Result_1409CBC10 Handler_1409CBC10::sub_00000001409CBC10(const Variant_1409CBC10* pVariant)
{
    if (pVariant->nKind == 0)
        return sub_00000001409CBC60(pVariant);
    if (pVariant->nKind == 1)
        return sub_00000001409CF5B0(pVariant);
    return Result_1409CBC10(true, false, 0);
}
