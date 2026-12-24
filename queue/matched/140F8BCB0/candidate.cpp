struct Key { void* a; void* b; };
extern void* g_0000000141D1F6E8;   // 0x0000000141D1F6E8
void sub_0000000140F32AF0(void* mgr, void* p, const Key& k);   // 0x0000000140F32AF0

// 0x0000000140F8BCB0
void sub_0000000140F8BCB0(void* p, const Key& k)
{
    sub_0000000140F32AF0(g_0000000141D1F6E8, p, Key(k));
}
