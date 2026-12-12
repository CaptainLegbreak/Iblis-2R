// 0x0000000141038850
void sub_0000000141038850(void** ppObj, void* unused, int (*pfn)(void*), int* pOut)
{
    *pOut = pfn(*ppObj);
}
