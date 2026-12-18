// Clears the floating-point status word, then restores the saved control word (mask 0x8001F).

extern "C" unsigned int __cdecl _clearfp();   // 0x00000001412F0E04
extern "C" unsigned int __cdecl _controlfp(unsigned int nNew, unsigned int nMask);   // 0x00000001412F0E74

// 0x0000000140A6FD10
void sub_0000000140A6FD10(const unsigned int* pControlWord)
{
    _clearfp();
    _controlfp(*pControlWord, 0x8001F);
}
