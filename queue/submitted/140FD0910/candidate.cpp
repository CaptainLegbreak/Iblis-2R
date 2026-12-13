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

void sub_0000000140FCC920(void* pTarget, long long nZero, void* pContext, int nKind, int nIndex, Value_140FD1870* pValue, Value_140FD1870* pDefault);   // 0x0000000140FCC920
// iblis: differs the second parameter is 64 bits wide: this caller passes its own fourth argument through with a full 64-bit move

// Passes the value (tagged 0x21) on with an empty default (tagged 0x21), as kind 1, slot -1, forwarding the caller's 64-bit fourth argument.
// 0x0000000140FD0910
void sub_0000000140FD0910(const Source_140FD1870* pSource, void* pTarget, void* pContext, long long nArg)
{
    Value_140FD1870 value;
    Value_140FD1870 empty;
    value.a = pSource->a;
    value.b = pSource->b;
    value.c = pSource->c;
    empty.a = 0;
    empty.b = 0;
    empty.c = 0;
    value.nType = 0x21;
    empty.nType = 0x21;
    sub_0000000140FCC920(pTarget, nArg, pContext, 1, -1, &value, &empty);
}
