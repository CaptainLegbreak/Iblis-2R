struct D2GlobalStateStrc
{
    char pad0x0000[0x6730];
    float fValue;                           // 0x6730
};

D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the verified unit 0x140648E30 discards the result; here the returned pointer is written through

// Stores the given value divided by 100 in the global state.
// 0x00000001400AB5E0
void sub_00000001400AB5E0(void* pUnused, const int* pValue)
{
    float fValue = (float)*pValue / 100.0f;
    sub_000000014085BA30()->fValue = fValue;
}
