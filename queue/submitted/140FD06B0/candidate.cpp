struct Source_140FD06B0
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

void sub_0000000140FCC920(void* pTarget, int nZero, void* pContext, int nKind, int nIndex, Value_140FD1870* pValue, Value_140FD1870* pDefault);   // 0x0000000140FCC920

// Passes two values, both tagged 0x21, as kind 0 with no slot (-1).
// 0x0000000140FD06B0
void sub_0000000140FD06B0(const Source_140FD06B0* pFirst, void* pTarget, const Source_140FD06B0* pSecond)
{
    Value_140FD1870 first;
    Value_140FD1870 second;
    first.nType = 0x21;
    second.nType = 0x21;
    first.a = pFirst->a;
    first.b = pFirst->b;
    first.c = pFirst->c;
    second.a = pSecond->a;
    second.b = pSecond->b;
    second.c = pSecond->c;
    sub_0000000140FCC920(pTarget, 0, 0, 0, -1, &first, &second);
}
