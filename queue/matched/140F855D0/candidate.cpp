void sub_0000000140F84810(void* p1, void* p2, unsigned int nFlags);   // 0x0000000140F84810

// Forwards with flag bit 0 cleared.
// 0x0000000140F855D0
void sub_0000000140F855D0(void* p1, void* p2, unsigned int nFlags)
{
    sub_0000000140F84810(p1, p2, nFlags & ~1u);
}
