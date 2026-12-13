struct Source_140FD2340
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
};

struct Value_140FD1870
{
    unsigned long long a;                   // 0x00
    unsigned int b;                         // 0x08
    unsigned int c;                         // 0x0C
    int nType;                              // 0x10

    Value_140FD1870() {}
};

void sub_0000000140FCC920(void* pTarget, long long nZero, void* pContext, int nKind, int nIndex, Value_140FD1870* pValue, Value_140FD1870* pDefault);   // 0x0000000140FCC920
// iblis: differs this caller forwards its own 64-bit fourth argument in the second slot (mov rdx, r11 with no truncation), so the slot is wider than int; the other callers all pass 0

// Passes the first value (tagged 0x22) and an empty second value (tagged 0x21), with the caller's third and fourth
// arguments, as kind 4, slot -1.
// 0x0000000140FD2340
void sub_0000000140FD2340(const Source_140FD2340* pFirst, void* pTarget, void* pContext, long long nArg)
{
    Value_140FD1870 first;
    Value_140FD1870 second;
    first.nType = 0x22;
    second.nType = 0x21;
    first.a = pFirst->a;
    first.b = pFirst->b;
    first.c = pFirst->c;
    second.a = 0;
    second.b = 0;
    second.c = 0;
    sub_0000000140FCC920(pTarget, nArg, pContext, 4, -1, &first, &second);
}
