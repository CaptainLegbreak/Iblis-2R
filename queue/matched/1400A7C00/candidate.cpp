struct D2UnknownStrc
{
    char unk0x0000[0x12650];
    int nValue;                              // 0x12650
};

D2UnknownStrc* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs 0x140648E30 declares it void() because it ignores the result; it returns the object whose field this sets

// 0x00000001400A7C00
void sub_00000001400A7C00(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    sub_000000014085BA30()->nValue = (int)nValue;
}
