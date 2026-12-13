extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_0000000141755E28[];   // 0x0000000141755E28
extern long long g_0000000141E0EDB8;   // 0x0000000141E0EDB8

struct Source_140F699F0
{
    void* pUnknown00;
    void* pData;                    // 0x08
};

struct Node_140F699F0
{
    const void* volatile pVtbl;     // 0x00; volatile stands in for the compiler-written base then derived vptr stores
    unsigned int nFlags;            // 0x08
    void* pUser;                    // 0x10
    void* pStorage;                 // 0x18
    Source_140F699F0* pSource;            // 0x20
    int nIndex;                     // 0x28
    void* pOwner;                   // 0x30
    void* pSourceData;              // 0x38
    unsigned char tStorage[0x48];   // 0x40
    long long* pType;               // 0x88
};

void sub_0000000140F69940(unsigned char* pStorage);   // 0x0000000140F69940

// Constructor: fills the base node fields, takes the source's data, initialises the inline storage and sets the type.
// 0x0000000140F699F0
Node_140F699F0* sub_0000000140F699F0(Node_140F699F0* pThis, Source_140F699F0* pSource, void* pOwner, void* pUser)
{
    pThis->nFlags = 0x80000013;
    pThis->pVtbl = g_00000001417320E0;
    pThis->pUser = pUser;
    pThis->pStorage = pThis->tStorage;
    pThis->pSource = pSource;
    pThis->nIndex = -1;
    pThis->pOwner = pOwner;
    pThis->pSourceData = pSource ? pSource->pData : nullptr;
    pThis->pVtbl = g_0000000141755E28;
    sub_0000000140F69940(pThis->tStorage);
    pThis->pType = &g_0000000141E0EDB8;
    return pThis;
}
