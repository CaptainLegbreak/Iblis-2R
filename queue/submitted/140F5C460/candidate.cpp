// 0x0000000140F5C460  creates a kind-0x12 node for the owner's context, builds its body and registers it.

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

struct Context_140F5C460
{
    char pad0x00[0x08];
    void* pRoot;                    // 0x08
};

struct Node_140F5C460
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    char pad0x0C[0x04];
    void* pSource;                  // 0x10
    void* pBody;                    // 0x18
    Context_140F5C460* pContext;    // 0x20
    int nIndex;                     // 0x28
    char pad0x2C[0x04];
    void* pName;                    // 0x30
    void* pRoot;                    // 0x38
    char body[0x48];                // 0x40
    void* pExtra;                   // 0x88
};

struct Owner_140F5C460
{
    char pad0x00[0x20];
    Context_140F5C460* pContext;    // 0x20
};

extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_00000001417B0948[];   // 0x00000001417B0948
struct sub_0000000140F6BFB0_Object;
void sub_0000000140F5D2B0(sub_0000000140F6BFB0_Object* pBody);   // 0x0000000140F5D2B0
struct Owner_1407ECDB0;
void sub_00000001407ECDB0(Owner_1407ECDB0* pOwner, unsigned long long nValue);   // 0x00000001407ECDB0

inline Node_140F5C460* Construct_140F5C460(Node_140F5C460* pNode, Context_140F5C460* pContext, void* pName, void* pSource)
{
    pNode->pVtbl = g_00000001417320E0;
    pNode->nKind = 0x12;
    pNode->nIndex = -1;
    pNode->pSource = pSource;
    pNode->pBody = pNode->body;
    pNode->pContext = pContext;
    pNode->pName = pName;
    pNode->pRoot = pContext ? pContext->pRoot : nullptr;
    pNode->pVtbl = g_00000001417B0948;
    sub_0000000140F5D2B0((sub_0000000140F6BFB0_Object*)pNode->body);
    pNode->pExtra = nullptr;
    return pNode;
}

// 0x0000000140F5C460
Node_140F5C460* sub_0000000140F5C460(Owner_140F5C460* pOwner, void* pName, void* pSource)
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0xE8, 8, 0) : sub_00000001407E2F70(0xE8, 8, 0);
    Node_140F5C460* pNode = pMemory ? Construct_140F5C460((Node_140F5C460*)pMemory, pOwner->pContext, pName, pSource) : nullptr;
    sub_00000001407ECDB0((Owner_1407ECDB0*)pOwner->pContext, (unsigned long long)pNode);
    return pNode;
}
