// BVT character creation: a global's dynamic initializer, written as a plain function (match.py cannot mark the
// compiler's ??__E symbol): stores what 0x1402D3150 returns in 0x142A9A2B0.

void* sub_00000001402D3150();   // 0x00000001402D3150
extern void* g_0000000142A9A2B0;   // 0x0000000142A9A2B0

// 0x00000001402D0C10
void sub_00000001402D0C10()
{
    g_0000000142A9A2B0 = sub_00000001402D3150();
}
