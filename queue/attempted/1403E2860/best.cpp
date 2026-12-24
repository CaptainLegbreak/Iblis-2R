struct D2Object1403E2860Strc;

typedef void (*PFN1403E2860)(void* pArg, unsigned char b11, unsigned char b10, D2Object1403E2860Strc* pObject);

struct D2Object1403E2860Strc
{
    void* p0;                           // 0x00
    PFN1403E2860 pfn;                   // 0x08
    unsigned char b10;                  // 0x10
    unsigned char b11;                  // 0x11

    void Call(void** ppArg);
};

// 0x00000001403E2860
void D2Object1403E2860Strc::Call(void** ppArg)
{
    pfn(*ppArg, b11, b10, this);
}
