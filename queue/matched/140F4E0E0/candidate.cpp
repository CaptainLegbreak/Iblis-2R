struct Source_140F4E0E0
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

void sub_0000000140F48650(void* pTarget, int nZero, void* pContext, int nKind, int nIndex, Value_140F4D5A0* pValue, Value_140F4D5A0* pDefault);   // 0x0000000140F48650

// Passes the value (tagged 0x22) on with an empty default (tagged 0x21), as kind 4, slot -1.
// 0x0000000140F4E0E0
void sub_0000000140F4E0E0(const Source_140F4E0E0* pSource, void* pTarget, void* pContext)
{
    Value_140F4D5A0 value;
    Value_140F4D5A0 empty;
    empty.nType = 0x21;
    value.nType = 0x22;
    value.a = pSource->a;
    value.b = pSource->b;
    value.c = pSource->c;
    empty.a = 0;
    empty.b = 0;
    empty.c = 0;
    sub_0000000140F48650(pTarget, 0, pContext, 4, -1, &value, &empty);
}
