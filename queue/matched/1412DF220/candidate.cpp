void sub_00000001412E3FD8();   // 0x00000001412E3FD8
void* sub_00000001412ADA20(void* p1, void (*pfn)(), void* p3, void* pValue);   // 0x00000001412ADA20

// 0x00000001412DF220
void* sub_00000001412DF220(void* p1, void* nValue, void* p3)
{
    return sub_00000001412ADA20(p1, sub_00000001412E3FD8, p3, &nValue);
}
