struct D2GlobalStateStrc
{
    char pad0x0000[0x6718];
    float fValue;                           // 0x6730
};

D2GlobalStateStrc* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs the verified unit 0x1405D9480 discards the result; here the returned pointer is written through

// Stores the given value divided by 100 in the global state.
// 0x000000014009A870
void sub_000000014009A870(void* pUnused, const int* pValue)
{
    float fValue = (float)*pValue / 100.0f;
    sub_00000001407EA880()->fValue = fValue;
}
