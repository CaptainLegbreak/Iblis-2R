struct Source_140FD1F80
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
};

struct Value_140FD1F80
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
    int nType;                              // 0x10

    Value_140FD1F80() {}
};

void sub_0000000140FCC920(void* pTarget, void* pOwner, void* pContext, int nKind, int nIndex, Value_140FD1F80* pValue, Value_140FD1F80* pDefault);   // 0x0000000140FCC920
// iblis: differs the second argument is a pointer: 0x140FCC920 tests it for null and reads [rdx+8], and this caller passes a full 64-bit register (the other callers pass 0)

// Passes the value (tagged 0x20) on with an empty default (tagged 0x21), as kind 3, slot 8, for the given owner.
// 0x0000000140FD1F80
void sub_0000000140FD1F80(const Source_140FD1F80* pSource, void* pTarget, void* pContext, void* pOwner)
{
    Value_140FD1F80 value;
    Value_140FD1F80 empty;
    value.nType = 0x20;
    empty.nType = 0x21;
    value.a = pSource->a;
    value.b = pSource->b;
    value.c = pSource->c;
    empty.a = 0;
    empty.b = 0;
    empty.c = 0;
    sub_0000000140FCC920(pTarget, pOwner, pContext, 3, 8, &value, &empty);
}
