typedef void (*FreeFn_140B8B640)(void* pMemory);
extern FreeFn_140B8B640 gpfn_0000000141997548;   // 0x0000000141997548

struct Strings_140B8B640
{
    void* p00;
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50
};

// Frees the ten buffers and clears them.
// 0x140B8B640
void sub_0000000140B8B640(Strings_140B8B640* pThis)
{
    gpfn_0000000141997548(pThis->p08);
    pThis->p08 = nullptr;
    gpfn_0000000141997548(pThis->p10);
    pThis->p10 = nullptr;
    gpfn_0000000141997548(pThis->p18);
    pThis->p18 = nullptr;
    gpfn_0000000141997548(pThis->p20);
    pThis->p20 = nullptr;
    gpfn_0000000141997548(pThis->p28);
    pThis->p28 = nullptr;
    gpfn_0000000141997548(pThis->p30);
    pThis->p30 = nullptr;
    gpfn_0000000141997548(pThis->p38);
    pThis->p38 = nullptr;
    gpfn_0000000141997548(pThis->p40);
    pThis->p40 = nullptr;
    gpfn_0000000141997548(pThis->p48);
    pThis->p48 = nullptr;
    gpfn_0000000141997548(pThis->p50);
    pThis->p50 = nullptr;
}
