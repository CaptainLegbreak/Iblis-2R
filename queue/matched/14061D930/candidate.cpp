struct D2Args14061D930Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
};

typedef void (*PFN14061D930)(void* p1, void* p2, void* p3, void* p4);

// Calls the given function with the arguments stored in the record.
// 0x000000014061D930
void sub_000000014061D930(D2Args14061D930Strc* pArgs, void* pUnused, PFN14061D930 pfn)
{
    pfn(pArgs->p0, pArgs->p10, pArgs->p20, pArgs->p30);
}
