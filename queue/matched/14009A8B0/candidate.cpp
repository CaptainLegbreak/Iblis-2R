struct D2UnknownStrc
{
    char unk0x0000[0x6714];
    char nValue;                              // 0x672C
};

D2UnknownStrc* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs 0x1405D9480 declares it void() because it ignores the result; it returns the object whose field this sets

// 0x000000014009A8B0
void sub_000000014009A8B0(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    sub_00000001407EA880()->nValue = (char)nValue;
}
