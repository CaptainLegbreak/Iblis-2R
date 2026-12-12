char* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the other unit treats it as an opaque void() callee; this caller uses the returned object pointer

// 0x00000001400A8430
void sub_00000001400A8430(void* pUnused, int* pValue)
{
    float fValue = (float)*pValue;
    *(float*)(sub_000000014085BA30() + 0x6690) = fValue;
}
