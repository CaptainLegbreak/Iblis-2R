// 0x0000000140F7FF40  creates a kind-0x8000000F node for the owner's context, clears its body and registers it.

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

struct Context_140F7FF40
{
    char pad0x00[0x08];
    void* pRoot;                    // 0x08
};

struct Node_140F7FF40
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    char pad0x0C[0x04];
    void* pSource;                  // 0x10
    void* pBody;                    // 0x18
    Context_140F7FF40* pContext;    // 0x20
    int nIndex;                     // 0x28
    char pad0x2C[0x04];
    void* pName;                    // 0x30
    void* pRoot;                    // 0x38
    char body[0x48];                // 0x40
    void* pExtra;                   // 0x88
};

struct Owner_140F7FF40
{
    char pad0x00[0x20];
    Context_140F7FF40* pContext;    // 0x20
};

extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_0000000141755E98[];   // 0x0000000141755E98

struct Body_140F7FF40
{
    int n00;                        // 0x00
    char pad04[0x4];
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    void* p18;                      // 0x18
    void* p20;                      // 0x20
    void* p28;                      // 0x28
    void* p30;                      // 0x30
    void* p38;                      // 0x38
    void* p40;                      // 0x40
    void* p48;                      // 0x48
    int n50;                        // 0x50
    char pad54[0x4];
    void* p58;                      // 0x58
    void** pStorage;                // 0x60
    char pad68[0x8];
    void* p70;                      // 0x70
    void* p78;                      // 0x78
    void* aStorage[2];              // 0x80
};

inline void Init_140F7FF40(Body_140F7FF40* pBody, void** ppRoot, void* pRoot)
{
    pBody->pStorage = pBody->aStorage;
    pBody->pStorage[0] = nullptr;
    pBody->pStorage[1] = nullptr;
    *ppRoot = pRoot;
    pBody->n00 = 0;
    pBody->p08 = nullptr;
    pBody->p10 = nullptr;
    pBody->p18 = nullptr;
    pBody->p20 = nullptr;
    pBody->p28 = nullptr;
    pBody->p30 = nullptr;
    pBody->p38 = nullptr;
    pBody->p40 = nullptr;
    pBody->n50 = 0;
    pBody->p58 = nullptr;
    pBody->p70 = nullptr;
    pBody->p78 = nullptr;
}

struct Owner_1407ECDB0;
void sub_00000001407ECDB0(Owner_1407ECDB0* pOwner, unsigned long long nValue);   // 0x00000001407ECDB0

inline Node_140F7FF40* Construct_140F7FF40(Node_140F7FF40* pNode, Context_140F7FF40* pContext, void* pName, void* pSource)
{
    pNode->pVtbl = g_00000001417320E0;
    pNode->nKind = (int)0x8000000F;
    pNode->pSource = pSource;
    pNode->pBody = pNode->body;
    pNode->pContext = pContext;
    pNode->nIndex = -1;
    pNode->pName = pName;
    void* pRoot = pContext ? pContext->pRoot : nullptr;
    ((Body_140F7FF40*)pNode->pBody)->p48 = nullptr;
    pNode->pVtbl = g_0000000141755E98;
    Init_140F7FF40((Body_140F7FF40*)pNode->pBody, &pNode->pRoot, pRoot);
    pNode->pExtra = nullptr;
    return pNode;
}

// 0x0000000140F7FF40
Node_140F7FF40* sub_0000000140F7FF40(Owner_140F7FF40* pOwner, void* pName, void* pSource)
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0xD0, 8, 0) : sub_00000001407E2F70(0xD0, 8, 0);
    Node_140F7FF40* pNode = pMemory ? Construct_140F7FF40((Node_140F7FF40*)pMemory, pOwner->pContext, pName, pSource) : nullptr;
    sub_00000001407ECDB0((Owner_1407ECDB0*)pOwner->pContext, (unsigned long long)pNode);
    return pNode;
}
