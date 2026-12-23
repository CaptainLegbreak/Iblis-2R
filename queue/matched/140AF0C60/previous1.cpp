// Frees a block unless it is the static empty block: through the installed free callback (with its context) when one
// is set, otherwise through sub_000000014157AA04.
typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);

void sub_000000014157AA04(void* pBlock);   // 0x000000014157AA04
// iblis: differs the block to free is passed through here; the other declaration ignores the argument
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458

// 0x0000000140AF0C60
void sub_0000000140AF0C60(void* pBlock)
{
    if (pBlock == g_00000001416EC0E8)
        return;
    if (g_0000000141F68458)
        g_0000000141F68458(g_0000000141F68450, pBlock);
    else
        sub_000000014157AA04(pBlock);
}
