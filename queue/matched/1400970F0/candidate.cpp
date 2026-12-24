struct D2UnknownStrc
{
    char unk0x0000[0x12640];
    int nValue;                              // 0x12650
};

D2UnknownStrc* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs 0x1405D9480 declares it void() because it ignores the result; it returns the object whose field this sets

// 0x00000001400970F0
void sub_00000001400970F0(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    sub_00000001407EA880()->nValue = (int)nValue;
}
