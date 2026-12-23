// 0x0000000140F5C7A0  creates the member "DefaultValueB2" (kind 4) for the owner's context, builds its body and registers it.

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

struct Context_140F5C7A0
{
    char pad0x00[0x08];
    void* pRoot;                    // 0x08
};

struct Node_140F5C7A0
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    char pad0x0C[0x04];
    void* pSource;                  // 0x10
    void* pBody;                    // 0x18
    Context_140F5C7A0* pContext;    // 0x20
    int nIndex;                     // 0x28
    char pad0x2C[0x04];
    void* pName;                    // 0x30
    void* pRoot;                    // 0x38
    char body[0x48];                // 0x40
    void* pExtra;                   // 0x88
};

struct Owner_140F5C7A0
{
    char pad0x00[0x20];
    Context_140F5C7A0* pContext;    // 0x20
};

extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_00000001417B0458[];   // 0x00000001417B0458
extern const char g_00000001417AFC38[];   // 0x00000001417AFC38
void sub_0000000140F5D210(void* pBody);   // 0x0000000140F5D210
// iblis: differs the definition's other two parameters are never read and nothing is passed for them here
struct Owner_1407ECDB0;
void sub_00000001407ECDB0(Owner_1407ECDB0* pOwner, unsigned long long nValue);   // 0x00000001407ECDB0

inline Node_140F5C7A0* Construct_140F5C7A0(Node_140F5C7A0* pNode, Context_140F5C7A0* pContext, void* pSource)
{
    pNode->pVtbl = g_00000001417320E0;
    pNode->nKind = 4;
    pNode->pName = (void*)g_00000001417B0458;
    pNode->pSource = pSource;
    pNode->pBody = pNode->body;
    pNode->pContext = pContext;
    pNode->nIndex = -1;
    pNode->pRoot = pContext ? pContext->pRoot : nullptr;
    pNode->pVtbl = g_00000001417AFC38;
    Node_140F5C7A0* const& pNode_2 = pNode;
    sub_0000000140F5D210(pNode_2->body);
    pNode_2->pExtra = nullptr;
    return pNode_2;
}

// 0x0000000140F5C7A0
Node_140F5C7A0* sub_0000000140F5C7A0(Owner_140F5C7A0* pOwner, void* pUnused, void* pSource)
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0xC0, 8, 0) : sub_00000001407E2F70(0xC0, 8, 0);
    Node_140F5C7A0* pNode = pMemory ? Construct_140F5C7A0((Node_140F5C7A0*)pMemory, pOwner->pContext, pSource) : nullptr;
    sub_00000001407ECDB0((Owner_1407ECDB0*)pOwner->pContext, (unsigned long long)pNode);
    return pNode;
}
