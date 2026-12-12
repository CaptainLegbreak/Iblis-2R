struct D2GlobalStateStrc
{
    char pad0x0000[0x6680];
    float fValue;                           // 0x6680
};

D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the verified unit 0x140648E30 discards the result; here the returned pointer is written through

// Stores the given value divided by 1000 in the global state.
// 0x00000001400A8510
void sub_00000001400A8510(void* pUnused, const int* pValue)
{
    float fValue = (float)*pValue / 1000.0f;
    sub_000000014085BA30()->fValue = fValue;
}
