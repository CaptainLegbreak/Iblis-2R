struct Source_140FD2EE0
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
};

struct Value_140FD2EE0
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
    int nType;                              // 0x10

    Value_140FD2EE0() {}
};

void sub_0000000140FCC920(void* pTarget, void* pExtra, void* pContext, int nKind, int nIndex, Value_140FD2EE0* pValue, Value_140FD2EE0* pDefault);   // 0x0000000140FCC920
// iblis: differs the second argument is passed on as a full 64-bit value here (zero in the 0x140FD2EE0 caller)

// Passes the value (tagged 0x20) on with an empty default (tagged 0x21), as kind 3, slot -1.
// 0x0000000140FD0EB0
void sub_0000000140FD0EB0(const Source_140FD2EE0* pSource, void* pTarget, void* pContext, void* pExtra)
{
    Value_140FD2EE0 value;
    Value_140FD2EE0 empty;
    value.nType = 0x20;
    empty.nType = 0x21;
    value.a = pSource->a;
    value.b = pSource->b;
    value.c = pSource->c;
    empty.a = 0;
    empty.b = 0;
    empty.c = 0;
    sub_0000000140FCC920(pTarget, pExtra, pContext, 3, -1, &value, &empty);
}
