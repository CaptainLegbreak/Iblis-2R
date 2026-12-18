// 0x000000014163A690  true unless a check callback is installed and enabled and its result differs from the expected one
// D2R-only: the callback 0x143BF2BC8, its enable flag 0x142A051C0 and the expected value 0x142A051C4.

typedef int (*sub_000000014163A690_Callback)();

extern sub_000000014163A690_Callback g_0000000143BF2BC8;   // 0x0000000143BF2BC8
extern bool g_0000000142A051C0;   // 0x0000000142A051C0
extern int g_0000000142A051C4;   // 0x0000000142A051C4

// 0x000000014163A690
bool sub_000000014163A690()
{
    if (g_0000000143BF2BC8 && g_0000000142A051C0)
    {
        return g_0000000143BF2BC8() == g_0000000142A051C4;
    }
    return true;
}
