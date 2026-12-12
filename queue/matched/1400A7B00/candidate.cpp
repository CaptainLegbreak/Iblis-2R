struct D2GlobalStateStrc
{
    char pad0x0000[0x6738];
    int nValue;                             // 0x6738
};

D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the other unit discards the result; here the returned pointer is written through at +0x6738

// Stores the given value plus one in the global state.
// 0x00000001400A7B00
void sub_00000001400A7B00(void* pUnused, const int* pValue)
{
    int nValue = *pValue + 1;
    sub_000000014085BA30()->nValue = nValue;
}
