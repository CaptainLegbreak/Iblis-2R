extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_00000001417AFC38[];   // 0x00000001417AFC38

struct Source_140F079B0
{
    void* pUnknown00;
    void* pData;                    // 0x08
};

struct Pair_140F079B0
{
    void* pFirst;                   // 0x00
    void* pSecond;                  // 0x08
};

struct Body_140F079B0
{
    int n00;                        // 0x00
    void* p08[8];                   // 0x08
    void* p48;                      // 0x48
    int n50;                        // 0x50
    void* p58;                      // 0x58
    Pair_140F079B0* pInline;             // 0x60
    char pad68[0x8];
    Pair_140F079B0 tInline;              // 0x70
};

struct Node_140F079B0
{
    const void* volatile pVtbl;     // 0x00; volatile stands in for the compiler-written base then derived vptr stores
    unsigned int nFlags;            // 0x08
    void* pUser;                    // 0x10
    void* pStorage;                 // 0x18
    Source_140F079B0* pSource;           // 0x20
    int nIndex;                     // 0x28
    void* pOwner;                   // 0x30
    void* pSourceData;              // 0x38
    Body_140F079B0 tBody;                // 0x40
};

inline void InitBody_140F079B0(Body_140F079B0* pBody)
{
    pBody->pInline = &pBody->tInline;
    pBody->pInline->pFirst = nullptr;
    pBody->pInline->pSecond = nullptr;
    pBody->p48 = nullptr;
    pBody->n00 = 0;
    for (int i = 0; i < 8; ++i)
        pBody->p08[i] = nullptr;
    pBody->n50 = 0;
    pBody->p58 = nullptr;
}

// Constructor: fills the base node fields, takes the source's data, then sets up the inline body.
// 0x0000000140F079B0
Node_140F079B0* sub_0000000140F079B0(Node_140F079B0* pThis, Source_140F079B0* pSource, void* pOwner, void* pUser)
{
    pThis->pVtbl = g_00000001417320E0;
    pThis->nFlags = 3;
    pThis->pUser = pUser;
    pThis->pStorage = &pThis->tBody;
    pThis->pSource = pSource;
    pThis->nIndex = -1;
    pThis->pOwner = pOwner;
    pThis->pSourceData = pSource ? pSource->pData : nullptr;
    pThis->pVtbl = g_00000001417AFC38;
    InitBody_140F079B0(&pThis->tBody);
    pThis->tBody.p48 = nullptr;
    return pThis;
}
