// Creates a ref-counted node bound to a source object (taking a reference on it), tells the source the node's mode,
// and returns the node in pResult with one reference held.
#include <intrin.h>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)

inline void* Alloc_140F57490(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

extern const char g_00000001416CF058[];   // 0x00000001416CF058
extern const char g_00000001416CCAF0[];   // 0x00000001416CCAF0

struct Source_140F57490
{
    void* pVtbl;
    long volatile nRefs;                    // 0x08
    char unk0x0C[4];

    void SetMode(int nMode);                // vtable slot 16
};

struct ISource_140F57490
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void SetMode(int nMode);        // 0x80
};

struct Node_140F57490
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    Node_140F57490* pSelf;                  // 0x10
    void* pOwner;                           // 0x18
    Source_140F57490* pSource;              // 0x20
    int nKind;                              // 0x28
    int nMode;                              // 0x2C
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
};

struct NodeRef_140F57490
{
    Node_140F57490* pNode;
};

// 0x0000000140F57490
NodeRef_140F57490* sub_0000000140F57490(NodeRef_140F57490* pResult, void* pOwner, Source_140F57490* pSource, int nKind, int nMode)
{
    Node_140F57490* pNode = (Node_140F57490*)Alloc_140F57490(sizeof(Node_140F57490), 8);
    if (pNode)
    {
        pNode->nRefs = 0;
        pNode->n0C = 0;
        pNode->pVtbl = g_00000001416CF058;
        pNode->pSelf = pNode;
        pNode->pOwner = pOwner;
        pNode->pSource = pSource;
        if (pSource)
            _InterlockedIncrement(&pSource->nRefs);
        pNode->nKind = nKind;
        pNode->pVtbl = g_00000001416CCAF0;
        pNode->nMode = nMode;
        pNode->p30 = nullptr;
        pNode->p38 = nullptr;
        pNode->p40 = nullptr;
        if (pNode->pSource)
            reinterpret_cast<ISource_140F57490*>(pNode->pSource)->SetMode(nMode);
        pResult->pNode = pNode;
        _InterlockedIncrement(&pNode->nRefs);
    }
    else
    {
        pResult->pNode = nullptr;
    }
    return pResult;
}
