struct Key { void* a; void* b; };
extern void* g_0000000141E0E918;   // 0x0000000141E0E918
void sub_0000000140FB7550(void* mgr, void* p, const Key& k);   // 0x0000000140FB7550

// 0x000000014100FF20
void sub_000000014100FF20(void* p, const Key& k)
{
    sub_0000000140FB7550(g_0000000141E0E918, p, Key(k));
}
