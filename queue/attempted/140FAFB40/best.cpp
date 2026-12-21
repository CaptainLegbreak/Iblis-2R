typedef void* (*AllocHook_140F67480)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140F67480 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

struct Owner_1407ECDB0;
void sub_00000001407ECDB0(Owner_1407ECDB0* pOwner, unsigned long long nNode);   // 0x00000001407ECDB0

extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_0000000141755EA8[];   // 0x0000000141755EA8

struct Scope_140FAFB40
{
    void* p0;
    void* pContext;                         // 0x08
};

struct Builder_140FAFB40
{
    char aUnk00[0x20];
    Scope_140FAFB40* pScope;                // 0x20
};

// The node's state block: counters, a list head pointing at its own inline end, and zeroed slots.
struct State_140FAFB40
{
    int n00;                                // +0x00
    void* a08[8];                           // +0x08
    void* p48;                              // +0x48
    int n50;                                // +0x50
    void* p58;                              // +0x58
    void** ppEnd;                           // +0x60, points at p78
    char pad68[0x10];
    void* p78;                              // +0x78
    void* p80;                              // +0x80

    State_140FAFB40()
    {
        p48 = 0;
        ppEnd = &p78;
        p78 = 0;
        p80 = 0;
        n00 = 0;
        for (int i = 0; i < 8; ++i)
            a08[i] = 0;
        n50 = 0;
        p58 = 0;
    }
};

struct NodeBase_140FAFB40
{
    const void* pVtbl;                      // 0x00
    int nType;                              // 0x08
    void* pArg;                             // 0x10
    State_140FAFB40* pState;                // 0x18
    Scope_140FAFB40* pScope;                // 0x20
    int nIndex;                             // 0x28
    const char* pszName;                    // 0x30
    void* pContext;                         // 0x38
};

struct Interpolator_140FAFB40 : NodeBase_140FAFB40
{
    State_140FAFB40 tState;                 // 0x40

    Interpolator_140FAFB40(Scope_140FAFB40* pNewScope, void* pNewArg)
    {
        pVtbl = g_00000001417320E0;
        nType = 7;
        pszName = "Interpolator";
        pArg = pNewArg;
        pState = &tState;
        pScope = pNewScope;
        nIndex = -1;
        pContext = pNewScope ? pNewScope->pContext : 0;
        pVtbl = g_0000000141755EA8;
        tState.p48 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// Allocates an interpolator node (0xC8 bytes) through the allocation hook (or the default allocator), builds it in
// the builder's scope and registers it there; a failed allocation registers a null node.
// 0x0000000140FAFB40
Interpolator_140FAFB40* sub_0000000140FAFB40(Builder_140FAFB40* pThis, void* pUnused, void* pArg)
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0xC8, 8, 0) : sub_00000001407E2F70(0xC8, 8, 0);
    Interpolator_140FAFB40* pNode = pMemory ? new (pMemory) Interpolator_140FAFB40(pThis->pScope, pArg) : 0;
    sub_00000001407ECDB0((Owner_1407ECDB0*)pThis->pScope, reinterpret_cast<unsigned long long>(pNode));
    return pNode;
}
