typedef float (*GetValueFn)(void* pContext);

// 0x0000000141005B00
void sub_0000000141005B00(void** ppContext, void* pUnused, GetValueFn pfnGetValue, float* pResult)
{
    *pResult = pfnGetValue(*ppContext);
}
