struct D2Object1403DFEA0Strc;

typedef void (*PFN1403DFEA0)(void* pArg, unsigned char b11, unsigned char b10, D2Object1403DFEA0Strc* pObject);

struct D2Object1403DFEA0Strc
{
    void* p0;                           // 0x00
    PFN1403DFEA0 pfn;                   // 0x08
    unsigned char b10;                  // 0x10
    unsigned char b11;                  // 0x11

    void Call(void** ppArg);
};

// 0x00000001403DFEA0
void D2Object1403DFEA0Strc::Call(void** ppArg)
{
    pfn(*ppArg, b11, b10, this);
}
