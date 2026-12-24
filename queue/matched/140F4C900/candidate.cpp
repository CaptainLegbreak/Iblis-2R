struct Source_140F4D5A0
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
};

struct Value_140F4D5A0
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
    int nType;                              // 0x10

    Value_140F4D5A0() {}
};

void sub_0000000140F48650(void* pTarget, long long nZero, void* pContext, int nKind, int nIndex, Value_140F4D5A0* pValue, Value_140F4D5A0* pDefault);   // 0x0000000140F48650
// iblis: differs the second parameter is 64 bits wide: this caller passes its own fourth argument through with a full 64-bit move

// Passes the value (tagged 0x21) and the default (tagged 0x21) on as kind 5, slot -1, with no context, forwarding the caller's 64-bit fourth argument.
// 0x0000000140F4C900
void sub_0000000140F4C900(const Source_140F4D5A0* pSource, void* pTarget, const Source_140F4D5A0* pDefault, long long nArg)
{
    Value_140F4D5A0 value;
    Value_140F4D5A0 dflt;
    value.a = pSource->a;
    value.b = pSource->b;
    value.c = pSource->c;
    dflt.a = pDefault->a;
    dflt.b = pDefault->b;
    dflt.c = pDefault->c;
    value.nType = 0x21;
    dflt.nType = 0x21;
    sub_0000000140F48650(pTarget, nArg, nullptr, 5, -1, &value, &dflt);
}
