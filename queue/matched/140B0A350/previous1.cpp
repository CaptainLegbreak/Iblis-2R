typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);

void sub_000000014157AA04(void* pBlock);   // 0x000000014157AA04
// iblis: differs the block to free is passed through here; the other declaration ignores the argument
void sub_0000000141435120(void* pObject);   // 0x0000000141435120
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458

struct Block_140B0A350
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* pObject;                          // 0x10
};

// Frees a block unless it is the static empty block (0x140AF0C60, inlined here).
inline void sub_0000000140AF0C60(void* pBlock)
{
    if (pBlock == g_00000001416EC0E8)
        return;
    if (g_0000000141F68458)
        g_0000000141F68458(g_0000000141F68450, pBlock);
    else
        sub_000000014157AA04(pBlock);
}

// Releases the block's object, then frees the block itself.
// 0x0000000140B0A350
void sub_0000000140B0A350(Block_140B0A350* pBlock)
{
    if (pBlock->pObject)
    {
        sub_0000000141435120(pBlock->pObject);
    }

    sub_0000000140AF0C60(pBlock);
}
