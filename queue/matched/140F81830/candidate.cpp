typedef float (*GetValueFn)(void* pContext);

// 0x0000000140F81830
void sub_0000000140F81830(void** ppContext, void* pUnused, GetValueFn pfnGetValue, float* pResult)
{
    *pResult = pfnGetValue(*ppContext);
}
