void sub_00000001404ABB2C();   // 0x00000001404ABB2C
void* sub_00000001412ADA20(void* p1, void (*pfn)(), void* p3, void* pValue);   // 0x00000001412ADA20

// 0x00000001412D3F70
void* sub_00000001412D3F70(void* p1, void* nValue, void* p3)
{
    return sub_00000001412ADA20(p1, sub_00000001404ABB2C, p3, &nValue);
}
