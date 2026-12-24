void sub_00000001401E1750(void* pArg, bool nArg);   // 0x00000001401E1750

// Forwards to 0x1401E1750 with a fixed second argument.
// 0x00000001401DCA10
void sub_00000001401DCA10(void* pArg)
{
    sub_00000001401E1750(pArg, true);
}
