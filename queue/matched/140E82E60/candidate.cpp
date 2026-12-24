typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50

struct Node_140E82E60;
struct Owner_14077BC90;

struct Builder_140E82E60
{
    char aUnk00[0x20];
    Owner_14077BC90* pScope;         // 0x20
};

Node_140E82E60* sub_0000000140E83720(void* pMemory, Owner_14077BC90* pScope, void* pFirst, void* pSecond);   // 0x0000000140E83720
void sub_000000014077BC90(Owner_14077BC90* pOwner, unsigned long long nNode);   // 0x000000014077BC90

// Allocates a 0xC8-byte node through the allocation hook (or the default allocator), constructs it in the builder's
// scope and registers it there, registering a null node when the allocation fails.
// 0x0000000140E82E60
Node_140E82E60* sub_0000000140E82E60(Builder_140E82E60* pThis, void* pFirst, void* pSecond)
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0xC8, 8, 0) : sub_0000000140771E50(0xC8, 8, 0);
    Node_140E82E60* pNode = pMemory ? sub_0000000140E83720(pMemory, pThis->pScope, pFirst, pSecond) : 0;
    sub_000000014077BC90(pThis->pScope, reinterpret_cast<unsigned long long>(pNode));
    return pNode;
}
