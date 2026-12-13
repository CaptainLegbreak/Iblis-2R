// Runs the one-time initializer, then hands back the two pointers it set up.
void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66480;   // 0x0000000141F66480
extern void* g_0000000141F66410;   // 0x0000000141F66410

// 0x00000001411831A0
void** sub_00000001411831A0(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66480;
    pOut[1] = g_0000000141F66410;
    return pOut;
}
