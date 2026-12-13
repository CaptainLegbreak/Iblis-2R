struct Source_140FD1C30
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
};

struct Value_140FD1C30
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
    int nType;                              // 0x10

    Value_140FD1C30() {}
};

void sub_0000000140FCC920(void* pTarget, int nZero, void* pContext, int nKind, int nIndex, Value_140FD1C30* pValue, Value_140FD1C30* pDefault);   // 0x0000000140FCC920

// Passes the value (tagged 0x20) on with an empty default (tagged 0x21), as kind 3, slot 6.
// 0x0000000140FD1C30
void sub_0000000140FD1C30(const Source_140FD1C30* pSource, void* pTarget, void* pContext)
{
    Value_140FD1C30 value;
    Value_140FD1C30 empty;
    empty.nType = 0x21;
    value.nType = 0x20;
    value.a = pSource->a;
    value.b = pSource->b;
    value.c = pSource->c;
    empty.a = 0;
    empty.b = 0;
    empty.c = 0;
    sub_0000000140FCC920(pTarget, 0, pContext, 3, 6, &value, &empty);
}
