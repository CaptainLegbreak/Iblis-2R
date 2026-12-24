typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);

void sub_00000001414E8158(void* pBlock);   // 0x00000001414E8158
// iblis: differs the block to free is passed through here; the other declaration ignores the argument
void sub_00000001413A62F0(void* pObject);   // 0x00000001413A62F0
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8

struct Block_140A905C0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* pObject;                          // 0x10
};

// Frees a block unless it is the static empty block (0x140A76ED0, inlined here).
inline void sub_0000000140A76ED0(void* pBlock)
{
    if (pBlock == "")
        return;
    if (g_0000000141E791E8)
        g_0000000141E791E8(g_0000000141E791E0, pBlock);
    else
        sub_00000001414E8158(pBlock);
}

// Releases the block's object, then frees the block itself.
// 0x0000000140A905C0
void sub_0000000140A905C0(Block_140A905C0* pBlock)
{
    if (pBlock->pObject)
    {
        sub_00000001413A62F0(pBlock->pObject);
    }

    sub_0000000140A76ED0(pBlock);
}
