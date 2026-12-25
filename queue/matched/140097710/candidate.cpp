struct D2GlobalStateStrc
{
    char pad0x0000[0x6680];
    float f6680;                            // 0x6680
};

D2GlobalStateStrc* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs the verified unit 0x1405D9480 discards the result; here the returned pointer is written through

// Stores the given value divided by 100 in the global state.
// 0x0000000140097710
void sub_0000000140097710(void* pUnused, const int* pValue)
{
    float fValue = (float)*pValue / 100.0f;
    sub_00000001407EA880()->f6680 = fValue;
}
