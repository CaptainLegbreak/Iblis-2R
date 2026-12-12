struct D2Callback1404C2330Strc
{
    void* p0;                           // 0x00
    void (*pfn)(void* p1, void* p2, void* p3);   // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
};

// 0x00000001404C2330
void sub_00000001404C2330(D2Callback1404C2330Strc* pCallback, void** ppValue)
{
    pCallback->pfn(*ppValue, pCallback->p18, pCallback->p10);
}
