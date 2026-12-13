struct Source_140FCEB30
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int nWidth;                    // 0x0C
};
struct Value_140FCEB30
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int nWidth;                    // 0x0C
    int nType;                              // 0x10

    Value_140FCEB30() {}
};
void sub_0000000140FCA240();   // 0x0000000140FCA240
struct Handler_140FCEB30
{
    void (*pfnHandle)();                    // 0x00
    int nFlags;                             // 0x08
};
void sub_0000000140FC9A00(void* pTarget, void* pContext, Value_140FCEB30* pValue, Handler_140FCEB30* pHandler);   // 0x0000000140FC9A00
// 0x0000000140FCEB30
void sub_0000000140FCEB30(const Source_140FCEB30* pSource, void* pTarget, void* pContext)
{
    unsigned int nWidth = pSource->nWidth ? pSource->nWidth : 4;
    Value_140FCEB30 tValue;
    tValue.nType = 0x1f;
    tValue.a = pSource->a;
    tValue.b = pSource->b;
    tValue.nWidth = nWidth;
    Handler_140FCEB30 tMade = { sub_0000000140FCA240, 0 };
    Handler_140FCEB30 tHandler = tMade;
    sub_0000000140FC9A00(pTarget, pContext, &tValue, &tHandler);
}
