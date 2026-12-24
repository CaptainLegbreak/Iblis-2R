struct Context_140779430
{
    char pad0x00[0x08];
    void* pRoot;                    // 0x08
};

struct Body_140779430
{
    int n00;                        // 0x00
    char pad0x04[0x04];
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
    char pad0x54[0x04];
    void* p58;                      // 0x58
    void** pStorage;                // 0x60
    char pad0x68[0x10];
    void* aStorage[2];              // 0x78

    // The body's initialiser, inlined across files by LTCG; it reaches past the node's 0x48-byte body slot.
    void Construct()
    {
        pStorage = aStorage;
        pStorage[0] = nullptr;
        pStorage[1] = nullptr;
        p48 = nullptr;
        n00 = 0;
        p08 = nullptr;
        p10 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
        n50 = 0;
        p58 = nullptr;
    }
};

struct Node_140779430
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    char pad0x0C[0x04];
    void* pSource;                  // 0x10
    void* pBody;                    // 0x18
    Context_140779430* pContext;    // 0x20
    int nIndex;                     // 0x28
    char pad0x2C[0x04];
    void* pName;                    // 0x30
    void* pRoot;                    // 0x38
    char body[0x48];                // 0x40
    void* pExtra;                   // 0x88
};

extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_0000000141668D78[];   // 0x0000000141668D78

// Kind-11 node constructor: base fields, the derived vtable, then the body built through pBody.
// 0x0000000140779430
Node_140779430* sub_0000000140779430(Node_140779430* pNode, Context_140779430* pContext, void* pName, void* pSource)
{
    pNode->pVtbl = g_0000000141645A60;
    pNode->nKind = 11;
    pNode->pSource = pSource;
    pNode->pBody = pNode->body;
    pNode->pContext = pContext;
    pNode->nIndex = -1;
    pNode->pName = pName;
    pNode->pRoot = pContext ? pContext->pRoot : nullptr;
    pNode->pVtbl = g_0000000141668D78;
    ((Body_140779430*)pNode->pBody)->Construct();
    pNode->pExtra = nullptr;
    return pNode;
}
