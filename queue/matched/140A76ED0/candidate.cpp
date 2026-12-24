// Frees a block unless it is the static empty block: through the installed free callback (with its context) when one
// is set, otherwise through sub_00000001414E8158.
typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);

void sub_00000001414E8158(void* pBlock);   // 0x00000001414E8158
// iblis: differs the block to free is passed through here; the other declaration ignores the argument
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8

// 0x0000000140A76ED0
void sub_0000000140A76ED0(void* pBlock)
{
    if (pBlock == "")
        return;
    if (g_0000000141E791E8)
        g_0000000141E791E8(g_0000000141E791E0, pBlock);
    else
        sub_00000001414E8158(pBlock);
}
