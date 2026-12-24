struct D2GlobalStateStrc
{
    char pad0x0000[0x66B8];
    int nValue;                             // 0x66B8
};

D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the verified unit 0x140648E30 discards the result; here the returned pointer is written through
extern int g_0000000141F684C0;   // 0x0000000141F684C0

// Stores the given value (a byte) in the global state when it changed, and its complement from 5 in a global.
// 0x00000001400A7EF0
void sub_00000001400A7EF0(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    D2GlobalStateStrc* pState = sub_000000014085BA30();
    unsigned char nByte = (unsigned char)nValue;
    if (pState->nValue != nByte)
    {
        pState->nValue = nByte;
        g_0000000141F684C0 = 5 - nByte;
    }
}
