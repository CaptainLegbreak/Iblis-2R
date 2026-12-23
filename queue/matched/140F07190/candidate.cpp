typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

struct Node_140F07190;
struct Owner_1407ECDB0;

struct Builder_140F07190
{
    char aUnk00[0x20];
    Owner_1407ECDB0* pScope;         // 0x20
};

Node_140F07190* sub_0000000140F07A50(void* pMemory, Owner_1407ECDB0* pScope, void* pFirst, void* pSecond);   // 0x0000000140F07A50
void sub_00000001407ECDB0(Owner_1407ECDB0* pOwner, unsigned long long nNode);   // 0x00000001407ECDB0

// Allocates a 0xC8-byte node through the allocation hook (or the default allocator), constructs it in the builder's
// scope and registers it there, registering a null node when the allocation fails.
// 0x0000000140F07190
Node_140F07190* sub_0000000140F07190(Builder_140F07190* pThis, void* pFirst, void* pSecond)
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0xC8, 8, 0) : sub_00000001407E2F70(0xC8, 8, 0);
    Node_140F07190* pNode = pMemory ? sub_0000000140F07A50(pMemory, pThis->pScope, pFirst, pSecond) : 0;
    sub_00000001407ECDB0(pThis->pScope, reinterpret_cast<unsigned long long>(pNode));
    return pNode;
}
