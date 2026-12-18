// Floating-point control guard constructor: saves the current control word twice, then masks all exceptions and
// sets 53-bit precision (_controlfp(0x8001F, 0x8001F)). Written from the disassembly.

extern "C" unsigned int __cdecl _controlfp(unsigned int nNew, unsigned int nMask);   // 0x00000001412F0E74

struct sub_0000000140A6FB90_Guard
{
    unsigned int nSaved;                             // +0x00
    unsigned int nCurrent;                           // +0x04
};

// 0x0000000140A6FB90
sub_0000000140A6FB90_Guard* sub_0000000140A6FB90(sub_0000000140A6FB90_Guard* pGuard)
{
    const unsigned int nControl = _controlfp(0, 0);
    pGuard->nSaved = nControl;
    pGuard->nCurrent = nControl;
    _controlfp(0x8001F, 0x8001F);
    return pGuard;
}
