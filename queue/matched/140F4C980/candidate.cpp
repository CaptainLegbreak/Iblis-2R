struct Source_140F4C980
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

// Passes two values, tagged 0x21 and 0x21, as kind 5 with slot -1.
// 0x0000000140F4C980
void sub_0000000140F4C980(const Source_140F4C980* pFirst, void* pTarget, const Source_140F4C980* pSecond)
{
    Value_140F4D5A0 first;
    Value_140F4D5A0 second;
    first.nType = 0x21;
    second.nType = 0x21;
    first.a = pFirst->a;
    first.b = pFirst->b;
    first.c = pFirst->c;
    second.a = pSecond->a;
    second.b = pSecond->b;
    second.c = pSecond->c;
    sub_0000000140F48650(pTarget, 0, 0, 5, -1, &first, &second);
}
