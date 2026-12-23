// 0x0000000140F5C870  creates a kind-5 node for the owner's context, builds its body and registers it.

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

struct Context_140F5C870
{
    char pad0x00[0x08];
    void* pRoot;                    // 0x08
};

struct Node_140F5C870
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    char pad0x0C[0x04];
    void* pSource;                  // 0x10
    void* pBody;                    // 0x18
    Context_140F5C870* pContext;    // 0x20
    int nIndex;                     // 0x28
    char pad0x2C[0x04];
    void* pName;                    // 0x30
    void* pRoot;                    // 0x38
    char body[0x48];                // 0x40
    void* pExtra;                   // 0x88
};

struct Owner_140F5C870
{
    char pad0x00[0x20];
    Context_140F5C870* pContext;    // 0x20
};

extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_00000001417B0468[];   // 0x00000001417B0468
extern const char g_0000000141755EA8[];   // 0x0000000141755EA8
void sub_0000000140F5D170(void* pBody);   // 0x0000000140F5D170
// iblis: differs the definition's other two parameters are never read and nothing is passed for them here
struct Owner_1407ECDB0;
void sub_00000001407ECDB0(Owner_1407ECDB0* pOwner, unsigned long long nValue);   // 0x00000001407ECDB0

inline Node_140F5C870* Construct_140F5C870(Node_140F5C870* pNode, Context_140F5C870* pContext, void* pSource)
{
    pNode->pVtbl = g_00000001417320E0;
    pNode->nKind = 5;
    pNode->pName = (void*)g_00000001417B0468;
    pNode->pSource = pSource;
    pNode->pBody = pNode->body;
    pNode->pContext = pContext;
    pNode->nIndex = -1;
    pNode->pRoot = pContext ? pContext->pRoot : nullptr;
    pNode->pVtbl = g_0000000141755EA8;
    Node_140F5C870* const& pNode_2 = pNode;
sub_0000000140F5D170(pNode_2->body);
    pNode_2->pExtra = nullptr;
    return pNode_2;
}

// 0x0000000140F5C870
Node_140F5C870* sub_0000000140F5C870(Owner_140F5C870* pOwner, void* pUnused, void* pSource)
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0xC8, 8, 0) : sub_00000001407E2F70(0xC8, 8, 0);
    Node_140F5C870* pNode = pMemory ? Construct_140F5C870((Node_140F5C870*)pMemory, pOwner->pContext, pSource) : nullptr;
    sub_00000001407ECDB0((Owner_1407ECDB0*)pOwner->pContext, (unsigned long long)pNode);
    return pNode;
}
