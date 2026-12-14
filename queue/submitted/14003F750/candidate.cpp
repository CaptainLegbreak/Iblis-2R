// Stands for the compiler's ??__E dynamic initializer of a half-to-float lookup table: the table object's
// constructor fills every entry with XMConvertHalfToFloat (DirectXMath, the version without the INF/NaN case),
// and its empty destructor thunk (??__F, folded with other empty functions) is registered with atexit.
extern "C" int __cdecl atexit(void(__cdecl* pFunc)());

extern unsigned int g_0000000141E2AF40[0x7FFF];   // 0x0000000141E2AF40
void sub_00000001415BA5B0();   // 0x00000001415BA5B0

inline unsigned int HalfToFloatBits(unsigned short wValue)
{
    unsigned int nMantissa = (unsigned int)(wValue & 0x03FF);
    unsigned int nExponent;
    if ((wValue & 0x7C00) != 0)
    {
        nExponent = (unsigned int)((wValue >> 10) & 0x1F);
    }
    else if (nMantissa != 0)
    {
        nExponent = 1;
        do
        {
            nExponent--;
            nMantissa <<= 1;
        } while ((nMantissa & 0x0400) == 0);
        nMantissa &= 0x03FF;
    }
    else
    {
        nExponent = (unsigned int)-112;
    }
    return ((wValue & 0x8000) << 16) | ((nExponent + 112) << 23) | (nMantissa << 13);
}

// 0x000000014003F750
void sub_000000014003F750()
{
    for (unsigned int i = 0; i < 0x7FFF; ++i)
    {
        g_0000000141E2AF40[i] = HalfToFloatBits((unsigned short)i);
    }
    atexit(sub_00000001415BA5B0);
}
