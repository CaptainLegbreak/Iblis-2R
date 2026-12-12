void sub_0000000140A5C884();   // 0x0000000140A5C884
void* sub_00000001413344F0(void* p1, void (*pfn)(), void* p3, void* pValue);   // 0x00000001413344F0

// 0x000000014136DF70
void* sub_000000014136DF70(void* p1, void* nValue, void* p3)
{
    return sub_00000001413344F0(p1, sub_0000000140A5C884, p3, &nValue);
}
