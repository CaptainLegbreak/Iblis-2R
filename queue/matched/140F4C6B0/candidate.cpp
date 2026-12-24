struct Source_140F4C6B0
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
};

struct Value_140F4C6B0
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
    int nType;                              // 0x10

    Value_140F4C6B0() {}
};

void sub_0000000140F48650(void* pTarget, int nZero, void* pContext, int nKind, int nIndex, Value_140F4C6B0* pValue, Value_140F4C6B0* pDefault);   // 0x0000000140F48650
// iblis: differs the value record is named for this unit; layout and call are the same

// Passes the value (tagged 0x20) on with an empty default (tagged 0x21), as kind 4, slot 7.
// 0x0000000140F4C6B0
void sub_0000000140F4C6B0(const Source_140F4C6B0* pSource, void* pTarget, void* pContext)
{
    Value_140F4C6B0 value;
    Value_140F4C6B0 empty;
    empty.nType = 0x21;
    value.nType = 0x21;
    value.a = pSource->a;
    value.b = pSource->b;
    value.c = pSource->c;
    empty.a = 0;
    empty.b = 0;
    empty.c = 0;
    sub_0000000140F48650(pTarget, 0, pContext, 1, -1, &value, &empty);
}
