void sub_0000000140519EE8();   // 0x0000000140519EE8
void* sub_0000000141382A20(void* p1, void (*pfn)(), void* p3, void* pValue);   // 0x0000000141382A20

// 0x0000000141379080
void* sub_0000000141379080(void* p1, unsigned short nValue, void* p3)
{
    return sub_0000000141382A20(p1, sub_0000000140519EE8, p3, &nValue);
}
