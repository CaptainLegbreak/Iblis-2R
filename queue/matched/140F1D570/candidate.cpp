// argument 5 of sub_0000000140F1CBB0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct Key16_140F1D570
{
    void* pValue;                           // 0x00
    int nA;                                 // 0x08
    int nB;                                 // 0x0C
    Key16_140F1D570(const Key16_140F1D570& tOther) : pValue(tOther.pValue), nA(tOther.nA), nB(tOther.nB) {}
};

struct Key12_140F1D570
{
    void* pValue;                           // 0x00
    int nA;                                 // 0x08
    Key12_140F1D570(const Key12_140F1D570& tOther) : pValue(tOther.pValue), nA(tOther.nA) {}
};

void sub_0000000140F1CBB0(Key16_140F1D570 tFirst, void* pArg2, void* pArg3, Key12_140F1D570 tLast, int nDropped);   // 0x0000000140F1CBB0
// iblis: differs the verified sibling declares the two structs as void* (they are passed by value)

// 0x0000000140F1D570
void sub_0000000140F1D570(void* pUnused, const Key16_140F1D570& tFirst, void* pArg2, void* pArg3, const Key12_140F1D570& tLast)
{
    sub_0000000140F1CBB0(tFirst, pArg2, pArg3, tLast, 0);
}
