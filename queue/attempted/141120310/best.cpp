// Constructs a subscriber: the session base subscribes to its owner's events, then the object gets its message, six
// locked id tables and an empty hash table.
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* pSection);

extern void* g_00000001417BFE40[];   // 0x00000001417BFE40
extern void* g_00000001417BFCA8[];   // 0x00000001417BFCA8
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

struct Source_141125650;
struct Session_141125650
{
    void** pVtbl;                           // 0x00
    Source_141125650* pOwner;               // 0x08
    void* aRemovers[3];                     // 0x10

    void Subscribe();   // 0x0000000141125650

    __forceinline Session_141125650(Source_141125650* pSource) : pOwner(pSource)
    {
        pVtbl = g_00000001417BFE40;
        aRemovers[0] = nullptr;
        aRemovers[1] = nullptr;
        aRemovers[2] = nullptr;
        Subscribe();
    }
};

struct Table_1411224F0
{
    unsigned long long nBuckets;         // 0x00
    void* pFirst;                        // 0x08
    void* pBuckets;                      // 0x10
    float fMaxLoad;                      // 0x18
};
Table_1411224F0** sub_00000001411224F0(Table_1411224F0** ppOut);   // 0x00000001411224F0

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Message_141120310
{
    void** pVtbl;                           // 0x00
    void* pInternalMetadata;                // 0x08
    int nCachedSize;                        // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    char pad1C[4];
    bool b20;                               // 0x20
    __forceinline Message_141120310() : pVtbl(g_00000001417CBD98), pInternalMetadata(nullptr)
    {
        memset(&n14, 0, (char*)&n18 - (char*)&n14 + sizeof(n18));
        nCachedSize = 0;
        b20 = false;
    }
};

struct UIntHashNode_14008B260;
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
    __forceinline UIntHashTable_14008B260() : nBucketCount(8), ppBuckets(nullptr), nSize(0), fMaxLoadFactor(1.0f) {}
};

struct Registry_1410FD550
{
    int nNextId;                            // 0x00
    char pad04[4];
    UIntHashTable_14008B260 tCallbacks;     // 0x08
    _RTL_CRITICAL_SECTION tLock;            // 0x28
    __forceinline Registry_1410FD550() : nNextId(0)
    {
        InitializeCriticalSection(&tLock);
    }
};

struct Base_141120310 : Session_141125650
{
    __forceinline Base_141120310(Source_141125650* pSource) : Session_141125650(pSource)
    {
        pVtbl = g_00000001417BFCA8;
    }
};

struct Table_141120310
{
    Table_1411224F0* pTable;
    __forceinline Table_141120310() { sub_00000001411224F0(&pTable); }
};

struct Object_141120310 : Base_141120310
{
    Message_141120310 tMessage;             // 0x28
    Registry_1410FD550 tRegistry0;          // 0x50
    Registry_1410FD550 tRegistry1;          // 0xA0
    Registry_1410FD550 tRegistry2;          // 0xF0
    Registry_1410FD550 tRegistry3;          // 0x140
    Registry_1410FD550 tRegistry4;          // 0x190
    Registry_1410FD550 tRegistry5;          // 0x1E0
    Table_141120310 tTable;                 // 0x230
    void* p238 = nullptr;                   // 0x238
    void* p240 = nullptr;                   // 0x240
    void* p248 = nullptr;                   // 0x248

    Object_141120310(Source_141125650* pSource);
};

// 0x0000000141120310
Object_141120310::Object_141120310(Source_141125650* pSource) : Base_141120310(pSource)
{
}
