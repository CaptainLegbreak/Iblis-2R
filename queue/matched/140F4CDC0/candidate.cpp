struct Source_140F4CDC0
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
};

struct Value_140F4CDC0
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
    int nType;                              // 0x10

    Value_140F4CDC0() {}
};

void sub_0000000140F48650(void* pTarget, void* pExtra, void* pContext, int nKind, int nIndex, Value_140F4CDC0* pValue, Value_140F4CDC0* pDefault);   // 0x0000000140F48650
// iblis: differs this caller passes a pointer as the second argument where the others pass 0

// Passes the value (tagged 0x20) on with an empty default (tagged 0x21), as kind 3, slot 0, with the extra pointer.
// 0x0000000140F4CDC0
void sub_0000000140F4CDC0(const Source_140F4CDC0* pSource, void* pTarget, void* pContext, void* pExtra)
{
    Value_140F4CDC0 value;
    Value_140F4CDC0 empty;
    value.nType = 0x20;
    empty.nType = 0x21;
    value.a = pSource->a;
    value.b = pSource->b;
    value.c = pSource->c;
    empty.a = 0;
    empty.b = 0;
    empty.c = 0;
    sub_0000000140F48650(pTarget, pExtra, pContext, 3, 0, &value, &empty);
}
