void sub_0000000141008AE0(void* p1, void* p2, unsigned int nFlags);   // 0x0000000141008AE0

// Forwards with flag bit 0 cleared.
// 0x00000001410098A0
void sub_00000001410098A0(void* p1, void* p2, unsigned int nFlags)
{
    sub_0000000141008AE0(p1, p2, nFlags & ~1u);
}
