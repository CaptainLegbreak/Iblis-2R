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

void sub_0000000140F48650(void* pTarget, void* pOwner, void* pContext, int nKind, int nIndex, Value_140F4D5A0* pValue, Value_140F4D5A0* pDefault);   // 0x0000000140F48650
// iblis: differs the verified tree declares the second parameter as int nZero; this caller passes its 64-bit fourth argument through whole (mov r11, r9), so it is pointer-sized

// Passes the first value (tagged 0x20) and the second (tagged 0x21) on as kind 3, slot 0, with no context.
// 0x0000000140F4D7F0
void sub_0000000140F4D7F0(const Source_140F4D5A0* pFirst, void* pTarget, const Source_140F4D5A0* pSecond, void* pOwner)
{
    Value_140F4D5A0 first;
    Value_140F4D5A0 second;
    first.nType = 0x20;
    second.nType = 0x21;
    first.a = pFirst->a;
    first.b = pFirst->b;
    first.c = pFirst->c;
    second.a = pSecond->a;
    second.b = pSecond->b;
    second.c = pSecond->c;
    sub_0000000140F48650(pTarget, pOwner, 0, 3, 6, &first, &second);
}
