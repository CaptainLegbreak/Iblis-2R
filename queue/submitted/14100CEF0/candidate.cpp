struct D2Args14100CEF0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    int n20;                            // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
};

typedef void (*PFN14100CEF0)(void* p1, void* p2, int n3, void* p4);

// Calls the given function with the arguments stored in the record.
// 0x000000014100CEF0
void sub_000000014100CEF0(D2Args14100CEF0Strc* pArgs, void* pUnused, PFN14100CEF0 pfn)
{
    pfn(pArgs->p0, pArgs->p10, pArgs->n20, pArgs->p30);
}
