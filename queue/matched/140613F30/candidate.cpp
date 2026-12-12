class Holder_0000000140613F30
{
public:
    Holder_0000000140613F30(Holder_0000000140613F30&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
    }
    void* pFirst;
    void* pSecond;
};

struct Callback_0000000140613F30
{
    void* pContext;
    void (*pfnCall)(Holder_0000000140613F30 tValue, int nValue);
};

// 0x0000000140613F30
void sub_0000000140613F30(Callback_0000000140613F30* pCallback, Holder_0000000140613F30* pValue, const int* pnValue)
{
    void (*pfnCall)(Holder_0000000140613F30 tValue, int nValue) = pCallback->pfnCall;
    int nValue = *pnValue;
    pfnCall(static_cast<Holder_0000000140613F30&&>(*pValue), nValue);
}
