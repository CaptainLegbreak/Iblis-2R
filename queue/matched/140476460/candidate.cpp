struct D2Callback140476460Strc
{
    void* p0;                           // 0x00
    void (*pfn)(void* p1, void* p2, void* p3);   // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
};

// 0x0000000140476460
void sub_0000000140476460(D2Callback140476460Strc* pCallback, void** ppValue)
{
    pCallback->pfn(*ppValue, pCallback->p18, pCallback->p10);
}
