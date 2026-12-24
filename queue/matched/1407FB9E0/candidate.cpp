// iblis: std:c++17
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1407FB9E0(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

struct Shared_0000000140614050;
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct Node_1407FB9E0
{
    char a00[0x10];
    Node_1407FB9E0* pPrevious;              // 0x10
    void* pNext;                            // 0x18
    void* pKey;                             // 0x20
    unsigned int nHash;                     // 0x28
    SharedRef_0000000140614050 tValue;      // 0x30
};

struct Array_1407FC2B0
{
    SharedRef_0000000140614050* pData;      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Ref_1407FBBB0;
bool sub_00000001407FBBB0(Array_1407FC2B0* pArray, const Ref_1407FBBB0* pValue, const void* pKey);   // 0x00000001407FBBB0
struct Object_1407FB510;
void sub_00000001407F77C0(Object_1407FB510* pObject);   // 0x00000001407F77C0
void sub_00000001407E8880(void* pThis);   // 0x00000001407E8880
struct Array_1407FB9E0 : Array_1407FC2B0
{
    __forceinline Array_1407FB9E0() { pData = nullptr; nCount = 0; nCapacity = 0; }
    __forceinline ~Array_1407FB9E0() { sub_00000001407E8880(this); }
};

struct List_1407FC010;
void sub_00000001407FC010(List_1407FC010* pList);   // 0x00000001407FC010
struct Table_1407FB9E0
{
    unsigned int nBuckets;                  // 0x00
    Node_1407FB9E0** pBuckets;              // 0x08
    unsigned int nFirst;                    // 0x10
    unsigned int nCount;                    // 0x14

    __forceinline ~Table_1407FB9E0()
    {
        sub_00000001407FC010((List_1407FC010*)this);
        if (pBuckets)
        {
            Free_1407FB9E0(pBuckets);
            pBuckets = nullptr;
        }
    }
    // Shows every value to the visitor until it returns true.
    __forceinline void Visit(Array_1407FC2B0* pArray)
    {
        for (unsigned int i = 0; i < nBuckets; ++i)
        {
            Node_1407FB9E0* p = pBuckets[i];
            while (p)
            {
                Node_1407FB9E0* const pPrevious = p->pPrevious;
                if (sub_00000001407FBBB0(pArray, (const Ref_1407FBBB0*)&p->tValue, &p->pKey))
                    return;
                p = pPrevious;
            }
        }
    }
};

struct Lock_1407FB9E0
{
    CRITICAL_SECTION tSection;

    __forceinline ~Lock_1407FB9E0() { DeleteCriticalSection(&tSection); }
};
struct Guard_1407FB9E0
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Guard_1407FB9E0(CRITICAL_SECTION* p) : pSection(p) { EnterCriticalSection(pSection); }
    __forceinline ~Guard_1407FB9E0() { LeaveCriticalSection(pSection); }
};

struct Map_1407FBC20;
typedef void (*Listener_1407FB750)(Map_1407FBC20* pObjects, Object_1407FB510* pPack, int nEvent);
void sub_00000001407FB510(Map_1407FBC20* pObjects, Object_1407FB510* pPack, int nEvent);   // 0x00000001407FB510

struct Files_1407FB750
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Listen(Listener_1407FB750 pfnListener, void* pObject);     // 0x100
    virtual void StopListening(Listener_1407FB750 pfnListener, void* pObject);   // 0x108
};
struct Registry_1407FB750
{
    Files_1407FB750* pFiles;                // 0x00
};

struct Array_1407FC200;
void sub_00000001407FC200(Array_1407FC200* p);   // 0x00000001407FC200
struct List_1407FB9E0
{
    void* a[2];                             // 0x00

    __forceinline ~List_1407FB9E0() { sub_00000001407FC200((Array_1407FC200*)this); }
};
struct Memory_1407FB9E0
{
    void* p;                                // 0x00

    __forceinline ~Memory_1407FB9E0()
    {
        if (p)
        {
            Free_1407FB9E0(p);
            p = nullptr;
        }
    }
};

extern const char g_0000000141756700[];   // 0x0000000141756700

struct __declspec(novtable) SystemBase_1407FB750
{
    virtual void Destroy(int nFlags);
    virtual Registry_1407FB750* GetRegistry();   // 0x08

    Registry_1407FB750* pRegistry;          // 0x08
};
static __forceinline Registry_1407FB750* RegistryOf_1407FB9E0(SystemBase_1407FB750* p) { return p->GetRegistry(); }

// The table of texts by name with its lock, which listens to the changes of the sets of files.
struct __declspec(novtable) System_1407FB750 : SystemBase_1407FB750
{
    Table_1407FB9E0 tTable;                 // 0x10
    Lock_1407FB9E0 tLock;                   // 0x28
    bool bClearing;                         // 0x50
    int n54;                                // 0x54
    List_1407FB9E0 tList;                   // 0x58
    unsigned int nThread;                   // 0x68
    Memory_1407FB9E0 tMemory;               // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80

    ~System_1407FB750();
};

// 0x00000001407FB9E0
System_1407FB750::~System_1407FB750()
{
    *(const void**)this = g_0000000141756700;
    {
        Guard_1407FB9E0 tGuard(&tLock.tSection);
        bClearing = true;
        Array_1407FB9E0 tValues;
        tTable.Visit(&tValues);
        for (unsigned int i = 0; i < tValues.nCount; ++i)
        {
            sub_00000001407F77C0((Object_1407FB510*)tValues.pData[i].pShared);
            sub_000000014061D0E0(&tValues.pData[i], nullptr);
        }
        bClearing = false;
    }
    if (RegistryOf_1407FB9E0(this)->pFiles)
        RegistryOf_1407FB9E0(this)->pFiles->StopListening(sub_00000001407FB510, this);
}
