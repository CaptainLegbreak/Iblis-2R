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

void sub_0000000140FCC920(void* pTarget, void* pOwner, void* pContext, int nKind, int nIndex, Value_140FD1870* pValue, Value_140FD1870* pDefault);   // 0x0000000140FCC920
// iblis: differs the verified tree declares the second parameter as int nZero; this caller passes its 64-bit fourth argument through whole (mov r11, r9), so it is pointer-sized

// Passes the first value (tagged 0x20) and the second (tagged 0x21) on as kind 3, slot 0, with no context.
// 0x0000000140FD1160
void sub_0000000140FD1160(const Source_140FD1870* pFirst, void* pTarget, const Source_140FD1870* pSecond, void* pOwner)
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
    sub_0000000140FCC920(pTarget, pOwner, 0, 3, 1, &first, &second);
}
