struct Key { void* a; void* b; };
extern void* g_0000000141D1F6E8;   // 0x0000000141D1F6E8
void sub_0000000140F32DA0(void* mgr, void* p, const Key& k);   // 0x0000000140F32DA0

// 0x0000000140F8BC80
void sub_0000000140F8BC80(void* p, const Key& k)
{
    sub_0000000140F32DA0(g_0000000141D1F6E8, p, Key(k));
}
