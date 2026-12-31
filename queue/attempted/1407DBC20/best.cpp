#include <atomic>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

// A thread's recording context: its recorders, one per frame in flight, and its upload buffer.
struct Recorder_14086BDD0
{
    void* pAllocator;                       // 0x00
    struct CommandList_14086BDD0* pList;    // 0x08
};
struct CommandList_14086BDD0
{
    char pad00[0x20];
    char tRecorder;                         // 0x20
};
struct ThreadContext_14086BDD0
{
    Recorder_14086BDD0* apRecorders[16];    // 0x00
    void* pObject;                          // 0x80
};
struct ContextLock_14086BDD0
{
    ThreadContext_14086BDD0* pContext;      // 0x00
    _RTL_SRWLOCK* pLock;                    // 0x08
    bool bLocked;                           // 0x10
    ThreadContext_14086BDD0* operator->() const { return pContext; }
    __forceinline ~ContextLock_14086BDD0()
    {
        if (bLocked)
            ReleaseSRWLockShared(pLock);
    }
};
extern char g_0000000141C1C460[];   // 0x0000000141C1C460
struct Interface_141C1C470;
extern Interface_141C1C470* g_0000000141C1C470;   // 0x0000000141C1C470
extern unsigned int g_0000000141C1C7A0;   // 0x0000000141C1C7A0
ContextLock_14086BDD0* sub_000000014086BDD0(void* pRenderer, ContextLock_14086BDD0* pResult);   // 0x000000014086BDD0

// A place given by its distance from the field that holds it.
struct RelativePointer
{
    int nOffset;                            // 0x00
    void* Get() { return (char*)this + nOffset; }
};
// The header of a texture file.
struct TextureHeader
{
    char pad00[6];
    unsigned char nKind;                    // 0x06  6: a cube map
    unsigned char nMips;                    // 0x07
    unsigned int nWidth;                    // 0x08
    unsigned int nHeight;                   // 0x0C
    char pad10[2];
    unsigned char nPlacement;               // 0x12
    char pad13[0x0D];
    RelativePointer tData;                  // 0x20
};
struct Texture
{
    std::atomic<int> nRefs;                 // 0x00
    void* pResource;                        // 0x08
    char pad10[0x10];
    unsigned int nMipsToDrop;               // 0x20
    char pad24[0xF0 - 0x24];
    std::atomic<void*> pView;               // 0xF0
    void* pFullView;                        // 0xF8
};
void sub_000000014090CA70(Interface_141C1C470* pDevice, void** ppUpload, void* pList, unsigned char nPlacement, void* pResource, void* pData, unsigned int nSlice, unsigned int nMips,
    unsigned int nWidth, unsigned int nHeight, unsigned int nMipsToDrop);   // 0x000000014090CA70

void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70
struct TextureRef
{
    Texture* p;                             // 0x00
    __forceinline TextureRef(const TextureRef& tOther) : p(nullptr)
    {
        if (tOther.p)
        {
            p = tOther.p;
            p->nRefs.fetch_add(1);
        }
    }
    __forceinline ~TextureRef()
    {
        if (p)
            sub_00000001407DBB70(p);
    }
    Texture* operator->() const { return p; }
};

struct List_00000001407DBE00;
bool sub_00000001407DBE00(List_00000001407DBE00* pList, void* const* ppItem);   // 0x00000001407DBE00
struct NamedList
{
    void* pName;                            // 0x00
    List_00000001407DBE00* pList;           // 0x08
};
extern _RTL_SRWLOCK g_0000000141D60558;   // 0x0000000141D60558
// iblis: differs the lock under the type name the imports take
extern void* g_0000000141D60600;   // 0x0000000141D60600
extern unsigned long long g_0000000141D60608;   // 0x0000000141D60608
struct Registry_1409A3300;
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300

template <class T, class F>
static inline void VisitLists(T& tTexture, F pfVisit)
{
    AcquireSRWLockShared(&g_0000000141D60558);
    NamedList* pEnd = (NamedList*)g_0000000141D60600 + g_0000000141D60608;
    for (NamedList* pEntry = (NamedList*)g_0000000141D60600; pEntry != pEnd; ++pEntry)
    {
        if (!pfVisit(pEntry->pList, (void* const*)&tTexture))
            break;
    }
    ReleaseSRWLockShared(&g_0000000141D60558);
}

// Uploads a texture's slices, all of them or the one asked for, and lets the full view take the place of the one in use.
// 0x00000001407DBC20
void sub_00000001407DBC20(TextureRef* pTexture, TextureHeader* pHeader, int nSlice)
{
    unsigned int nFirst;
    unsigned int nCount;
    if (nSlice < 0)
    {
        nFirst = 0;
        nCount = pHeader->nKind == 6 ? 6 : 1;
    }
    else
    {
        nFirst = nSlice;
        nCount = 1;
    }
    {
        ContextLock_14086BDD0 tContext;
        sub_000000014086BDD0(g_0000000141C1C460, &tContext);
        Recorder_14086BDD0** ppRecorder = &tContext->apRecorders[g_0000000141C1C7A0];
        void** ppUpload = &tContext->pObject;
        for (unsigned int i = 0; i < nCount; ++i)
        {
            Texture* pInto = pTexture->p;
            CommandList_14086BDD0* pList = (*ppRecorder)->pList;
            sub_000000014090CA70(g_0000000141C1C470, ppUpload, pList ? &pList->tRecorder : nullptr, pHeader->nPlacement, pTexture->p->pResource, pHeader->tData.Get(),
                nFirst + i, pHeader->nMips, pHeader->nWidth, pHeader->nHeight, (*pTexture)->nMipsToDrop);
        }
    }
    void* pOld = (*pTexture)->pView.exchange((*pTexture)->pFullView);
    if (pOld != (*pTexture)->pFullView)
    {
        TextureRef tTexture(*pTexture);
        VisitLists(tTexture, sub_00000001407DBE00);
        sub_00000001409A3300(&g_0000000141C1D818, 0x19, pOld);
    }
}
