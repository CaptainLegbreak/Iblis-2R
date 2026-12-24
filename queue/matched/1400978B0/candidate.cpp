char* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs the other unit treats it as an opaque void() callee; this caller uses the returned object pointer

// 0x00000001400978B0
void sub_00000001400978B0(void* pUnused, int* pValue)
{
    float fValue = (float)*pValue;
    *(float*)(sub_00000001407EA880() + 0x666C) = fValue;
}
