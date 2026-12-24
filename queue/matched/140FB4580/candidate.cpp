// 0x0000000140FB4580
void sub_0000000140FB4580(void** ppObj, void* unused, int (*pfn)(void*), int* pOut)
{
    *pOut = pfn(*ppObj);
}
