struct Source_140FD1870
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
};

struct Value_140FD1870
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
    int nType;                              // 0x10

    Value_140FD1870() {}
};

void sub_0000000140FCC920(void* pTarget, int nZero, void* pContext, int nKind, int nIndex, Value_140FD1870* pValue, Value_140FD1870* pDefault);   // 0x0000000140FCC920

// Passes the first value (tagged 0x20) and the second (tagged 0x21) on as kind 3, slot 5, with no context.
// 0x0000000140FD1960
void sub_0000000140FD1960(const Source_140FD1870* pFirst, void* pTarget, const Source_140FD1870* pSecond)
{
    Value_140FD1870 first;
    Value_140FD1870 second;
    first.nType = 0x20;
    second.nType = 0x21;
    first.a = pFirst->a;
    first.b = pFirst->b;
    first.c = pFirst->c;
    second.a = pSecond->a;
    second.b = pSecond->b;
    second.c = pSecond->c;
    sub_0000000140FCC920(pTarget, 0, 0, 3, 5, &first, &second);
}
