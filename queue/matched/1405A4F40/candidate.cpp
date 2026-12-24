class Holder_00000001405A4F40
{
public:
    Holder_00000001405A4F40(Holder_00000001405A4F40&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
    }
    void* pFirst;
    void* pSecond;
};

struct Callback_00000001405A4F40
{
    void* pContext;
    void (*pfnCall)(Holder_00000001405A4F40 tValue, int nValue);
};

// 0x00000001405A4F40
void sub_00000001405A4F40(Callback_00000001405A4F40* pCallback, Holder_00000001405A4F40* pValue, const int* pnValue)
{
    void (*pfnCall)(Holder_00000001405A4F40 tValue, int nValue) = pCallback->pfnCall;
    int nValue = *pnValue;
    pfnCall(static_cast<Holder_00000001405A4F40&&>(*pValue), nValue);
}
