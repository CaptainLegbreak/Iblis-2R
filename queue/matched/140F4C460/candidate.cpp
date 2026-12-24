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

// Passes the value (tagged 0x21) on with an empty default (tagged 0x21), as kind 0, slot -1, forwarding the caller's 64-bit fourth argument.
// 0x0000000140F4C460
void sub_0000000140F4C460(const Source_140F4D5A0* pSource, void* pTarget, void* pContext, long long nArg)
{
    Value_140F4D5A0 value;
    Value_140F4D5A0 empty;
    value.a = pSource->a;
    value.b = pSource->b;
    value.c = pSource->c;
    empty.a = 0;
    empty.b = 0;
    empty.c = 0;
    value.nType = 0x21;
    empty.nType = 0x21;
    sub_0000000140F48650(pTarget, nArg, pContext, 0, -1, &value, &empty);
}
