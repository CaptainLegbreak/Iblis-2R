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

extern void* g_00000001416D2860[];   // 0x00000001416D2860
extern void* g_00000001416D26D8[];   // 0x00000001416D26D8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8

struct Source_1410A0F20;
struct Session_1410A0F20
{
    void** pVtbl;                           // 0x00
    Source_1410A0F20* pOwner;               // 0x08
    void* aRemovers[3];                     // 0x10

    void Subscribe();   // 0x00000001410A0F20

    __forceinline Session_1410A0F20(Source_1410A0F20* pSource) : pOwner(pSource)
    {
        pVtbl = g_00000001416D2860;
        aRemovers[0] = nullptr;
        aRemovers[1] = nullptr;
        aRemovers[2] = nullptr;
        Subscribe();
    }
};

struct Table_14109DDC0
{
    unsigned long long nBuckets;         // 0x00
    void* pFirst;                        // 0x08
    void* pBuckets;                      // 0x10
    float fMaxLoad;                      // 0x18
};
Table_14109DDC0** sub_000000014109DDC0(Table_14109DDC0** ppOut);   // 0x000000014109DDC0

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Message_14109BBE0
{
    void** pVtbl;                           // 0x00
    void* pInternalMetadata;                // 0x08
    int nCachedSize;                        // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    char pad1C[4];
    bool b20;                               // 0x20
    __forceinline Message_14109BBE0() : pVtbl(g_00000001416DE3E8), pInternalMetadata(nullptr)
    {
        memset(&n14, 0, (char*)&n18 - (char*)&n14 + sizeof(n18));
        nCachedSize = 0;
        b20 = false;
    }
};

struct UIntHashNode_14007C1C0;
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
    __forceinline UIntHashTable_14007C1C0() : nBucketCount(8), ppBuckets(nullptr), nSize(0), fMaxLoadFactor(1.0f) {}
};

struct Registry_1410790B0
{
    int nNextId;                            // 0x00
    char pad04[4];
    UIntHashTable_14007C1C0 tCallbacks;     // 0x08
    _RTL_CRITICAL_SECTION tLock;            // 0x28
    __forceinline Registry_1410790B0() : nNextId(0)
    {
        InitializeCriticalSection(&tLock);
    }
};

struct Base_14109BBE0 : Session_1410A0F20
{
    __forceinline Base_14109BBE0(Source_1410A0F20* pSource) : Session_1410A0F20(pSource)
    {
        pVtbl = g_00000001416D26D8;
    }
};

struct Table_14109BBE0
{
    Table_14109DDC0* pTable;
    __forceinline Table_14109BBE0() { sub_000000014109DDC0(&pTable); }
};

struct Object_14109BBE0 : Base_14109BBE0
{
    Message_14109BBE0 tMessage;             // 0x28
    Registry_1410790B0 tRegistry0;          // 0x50
    Registry_1410790B0 tRegistry1;          // 0xA0
    Registry_1410790B0 tRegistry2;          // 0xF0
    Registry_1410790B0 tRegistry3;          // 0x140
    Registry_1410790B0 tRegistry4;          // 0x190
    Registry_1410790B0 tRegistry5;          // 0x1E0
    Table_14109BBE0 tTable;                 // 0x230
    void* p238 = nullptr;                   // 0x238
    void* p240 = nullptr;                   // 0x240
    void* p248 = nullptr;                   // 0x248

    Object_14109BBE0(Source_1410A0F20* pSource);
};

// 0x000000014109BBE0
Object_14109BBE0::Object_14109BBE0(Source_1410A0F20* pSource) : Base_14109BBE0(pSource)
{
}
