struct Source_140F4A860
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int nWidth;                    // 0x0C
};
struct Value_140F4A860
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int nWidth;                    // 0x0C
    int nType;                              // 0x10

    Value_140F4A860() {}
};
void sub_0000000140F45F70();   // 0x0000000140F45F70
struct Handler_140F4A860
{
    void (*pfnHandle)();                    // 0x00
    int nFlags;                             // 0x08
};
void sub_0000000140F45730(void* pTarget, void* pContext, Value_140F4A860* pValue, Handler_140F4A860* pHandler);   // 0x0000000140F45730
// 0x0000000140F4A860
void sub_0000000140F4A860(const Source_140F4A860* pSource, void* pTarget, void* pContext)
{
    unsigned int nWidth = pSource->nWidth ? pSource->nWidth : 4;
    Value_140F4A860 tValue;
    tValue.nType = 0x1f;
    tValue.a = pSource->a;
    tValue.b = pSource->b;
    tValue.nWidth = nWidth;
    Handler_140F4A860 tMade = { sub_0000000140F45F70, 0 };
    Handler_140F4A860 tHandler = tMade;
    sub_0000000140F45730(pTarget, pContext, &tValue, &tHandler);
}
