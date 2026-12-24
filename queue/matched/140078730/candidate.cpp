struct D2ResultStrc
{
    long long nA;                           // 0x00
    long long nB;                           // 0x08
    long long nC;                           // 0x10
};

struct D2CallbackStrc
{
    void* pUnknown;                         // 0x00
    void (*pfnFill)(D2ResultStrc*);         // 0x08
};

// Fills the result through the callback stored in the record and returns it.
// 0x0000000140078730
D2ResultStrc* sub_0000000140078730(D2CallbackStrc* pRecord, D2ResultStrc* pResult)
{
    pRecord->pfnFill(pResult);
    return pResult;
}
