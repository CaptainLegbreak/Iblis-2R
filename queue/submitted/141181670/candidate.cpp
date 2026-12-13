// Runs the one-time initializer, then hands back the two pointers it set up.
void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F663D0;   // 0x0000000141F663D0
extern void* g_0000000141F662B8;   // 0x0000000141F662B8

// 0x0000000141181670
void** sub_0000000141181670(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F663D0;
    pOut[1] = g_0000000141F662B8;
    return pOut;
}
