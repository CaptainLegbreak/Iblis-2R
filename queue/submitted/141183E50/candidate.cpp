// Runs the one-time initializer, then hands back the two pointers it set up.
void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66320;   // 0x0000000141F66320
extern void* g_0000000141F66280;   // 0x0000000141F66280

// 0x0000000141183E50
void** sub_0000000141183E50(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66320;
    pOut[1] = g_0000000141F66280;
    return pOut;
}
