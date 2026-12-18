// 0x000000014126BED0  writes the two doubles at +0x08 and +0x10 through 0x141264090
// D2R-only: serialises a two-double value (a range or a point) into the writer.

struct sub_000000014126BED0_Value
{
    void* p00;                                         // +0x00
    double dFirst;                                     // +0x08
    double dSecond;                                    // +0x10
};

void sub_0000000141264090(void* pWriter, double dValue);   // 0x0000000141264090

// 0x000000014126BED0
void sub_000000014126BED0(sub_000000014126BED0_Value* pValue, void* pWriter)
{
    sub_0000000141264090(pWriter, pValue->dFirst);
    sub_0000000141264090(pWriter, pValue->dSecond);
}
