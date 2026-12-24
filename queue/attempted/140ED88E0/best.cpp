#include <new>
// 0x0000000140ED88E0  creates a kind-0x13 node for the owner's context, builds its body and registers it.

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50

struct Context_140ED88E0
{
    char pad0x00[0x08];
    void* pRoot;                    // 0x08
};

class sub_0000000140772850
{
public:
    sub_0000000140772850();   // 0x0000000140772850

    long long m_nValue;                   // +0x00
};

extern long long g_0000000141D1FE08;   // 0x0000000141D1FE08

struct Body_140ED88E0
{
    int n00;                        // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    void* p18;                      // 0x18
    void* p20;                      // 0x20
    void* p28;                      // 0x28
    void* p30;                      // 0x30
    void* p38;                      // 0x38
    void* p40;                      // 0x40
    void* pDefault;                 // 0x48
    int n50;                        // 0x50
    void* p58;                      // 0x58
    void** pData;                   // 0x60
    sub_0000000140772850 aSlots[2]; // 0x68
    void* p78;                      // 0x78
    void* aInline[2];               // 0x80

    Body_140ED88E0()
        : n00(0), p08(nullptr), p10(nullptr), p18(nullptr), p20(nullptr), p28(nullptr), p30(nullptr), p38(nullptr), p40(nullptr), pDefault(nullptr), n50(0), p58(nullptr), pData(aInline), p78(nullptr)
    {
        aInline[0] = nullptr;
        aInline[1] = nullptr;
    }
};

struct Node_140ED88E0
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    char pad0x0C[0x04];
    void* pSource;                  // 0x10
    void* pBody;                    // 0x18
    Context_140ED88E0* pContext;    // 0x20
    int nIndex;                     // 0x28
    char pad0x2C[0x04];
    void* pName;                    // 0x30
    void* pRoot;                    // 0x38
    Body_140ED88E0 tBody;           // 0x40
};

struct Owner_140ED88E0
{
    char pad0x00[0x20];
    Context_140ED88E0* pContext;    // 0x20
};

extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_00000001416C2640[];   // 0x00000001416C2640
struct Owner_14077BC90;
void sub_000000014077BC90(Owner_14077BC90* pOwner, unsigned long long nValue);   // 0x000000014077BC90

inline Node_140ED88E0* Construct_140ED88E0(Node_140ED88E0* pNode, Context_140ED88E0* pContext, void* pName, void* pSource)
{
    pNode->pVtbl = g_0000000141645A60;
    pNode->nKind = 0x13;
    pNode->nIndex = -1;
    pNode->pSource = pSource;
    pNode->pBody = &pNode->tBody;
    pNode->pContext = pContext;
    pNode->pName = pName;
    pNode->pRoot = pContext ? pContext->pRoot : nullptr;
    pNode->pVtbl = g_00000001416C2640;
    new (&pNode->tBody) Body_140ED88E0();
    pNode->tBody.pDefault = &g_0000000141D1FE08;
    return pNode;
}

// 0x0000000140ED88E0
Node_140ED88E0* sub_0000000140ED88E0(Owner_140ED88E0* pOwner, void* pName, void* pSource)
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0xD0, 8, 0) : sub_0000000140771E50(0xD0, 8, 0);
    Node_140ED88E0* pNode = nullptr;
    if (pMemory)
        pNode = Construct_140ED88E0((Node_140ED88E0*)pMemory, pOwner->pContext, pName, pSource);
    sub_000000014077BC90((Owner_14077BC90*)pOwner->pContext, (unsigned long long)pNode);
    return pNode;
}
