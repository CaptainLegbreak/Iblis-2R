void sub_00000001404ABB58();   // 0x00000001404ABB58
void* sub_00000001412F41D0(void* p1, void (*pfn)(), void* p3, void* pValue);   // 0x00000001412F41D0

// 0x00000001412EA550
void* sub_00000001412EA550(void* p1, unsigned short nValue, void* p3)
{
    return sub_00000001412F41D0(p1, sub_00000001404ABB58, p3, &nValue);
}
