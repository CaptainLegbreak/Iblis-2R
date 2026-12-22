extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141de7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407e2f70
struct Context_140F5C870 { char pad0x00[0x08]; void* pRoot; };
struct Node_140F5C870
{
    const void* pVtbl; int nKind; char pad0x0C[0x04]; void* pSource; void* pBody;
    Context_140F5C870* pContext; int nIndex; char pad0x2C[0x04]; const void* pAt30;
    void* pRoot; char body[0x48]; void* pExtra;
};
struct Owner_140F5C870 { char pad0x00[0x20]; Context_140F5C870* pContext; };
extern const char g_00000001417320E0[]; // 0x00000001417320e0
extern const char g_00000001417B0468[]; // 0x00000001417b0458
extern const char g_0000000141755EA8[]; // 0x00000001417afc38
struct sub_0000000140F6BFB0_Object;
void sub_0000000140F5D170(sub_0000000140F6BFB0_Object* pBody); // 0x0000000140f5d210
struct Owner_1407ECDB0;
void sub_00000001407ECDB0(Owner_1407ECDB0* pOwner, unsigned long long nValue); // 0x00000001407ecdb0
inline Node_140F5C870* Construct_140F5C870(Node_140F5C870* pNode, Context_140F5C870* pContext, void* pSource)
{
    pNode->pVtbl = g_00000001417320E0;
    const void* pAt30 = g_00000001417B0468;
    _ReadWriteBarrier();
    pNode->nKind = 5;
    pNode->pAt30 = pAt30;
    pNode->pBody = pNode->body;
    _ReadWriteBarrier();
    pNode->pSource = pSource;
    pNode->pContext = pContext;
    pNode->nIndex = -1;
    pNode->pRoot = pContext ? pContext->pRoot : nullptr;
    pNode->pVtbl = g_0000000141755EA8;
    sub_0000000140F5D170((sub_0000000140F6BFB0_Object*)pNode->body);
    pNode->pExtra = nullptr;
    return pNode;
}
// 0x0000000140F5C870
Node_140F5C870* sub_0000000140F5C870(Owner_140F5C870* pOwner, void* pUnused, void* pSource)
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0xC8, 8, 0) : sub_00000001407E2F70(0xC8, 8, 0);
    Node_140F5C870* pNode = pMemory ? Construct_140F5C870((Node_140F5C870*)pMemory, pOwner->pContext, pSource) : nullptr;
    sub_00000001407ECDB0((Owner_1407ECDB0*)pOwner->pContext, (unsigned long long)pNode);
    return pNode;
}
