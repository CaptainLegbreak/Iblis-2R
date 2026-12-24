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

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_14078A8C0(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

struct Node_14078A8C0
{
    char a00[0x10];
    Node_14078A8C0* pPrevious;              // 0x10
    void* pNext;                            // 0x18
    void* pKey;                             // 0x20
    unsigned int nHash;                     // 0x28
    SharedRef_00000001405A5060 tValue;      // 0x30
};

struct Array_14078B190
{
    SharedRef_00000001405A5060* pData;      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Ref_14078AA90;
bool sub_000000014078AA90(Array_14078B190* pArray, const Ref_14078AA90* pValue, const void* pKey);   // 0x000000014078AA90
struct Object_14078A3F0;
void sub_00000001407866A0(Object_14078A3F0* pObject);   // 0x00000001407866A0
void sub_0000000140777760(void* pThis);   // 0x0000000140777760
struct Array_14078A8C0 : Array_14078B190
{
    __forceinline Array_14078A8C0() { pData = nullptr; nCount = 0; nCapacity = 0; }
    __forceinline ~Array_14078A8C0() { sub_0000000140777760(this); }
};

struct List_14078AEF0;
void sub_000000014078AEF0(List_14078AEF0* pList);   // 0x000000014078AEF0
struct Table_14078A8C0
{
    unsigned int nBuckets;                  // 0x00
    Node_14078A8C0** pBuckets;              // 0x08
    unsigned int nFirst;                    // 0x10
    unsigned int nCount;                    // 0x14

    __forceinline ~Table_14078A8C0()
    {
        sub_000000014078AEF0((List_14078AEF0*)this);
        if (pBuckets)
        {
            Free_14078A8C0(pBuckets);
            pBuckets = nullptr;
        }
    }
    // Shows every value to the visitor until it returns true.
    __forceinline void Visit(Array_14078B190* pArray)
    {
        for (unsigned int i = 0; i < nBuckets; ++i)
        {
            Node_14078A8C0* p = pBuckets[i];
            while (p)
            {
                Node_14078A8C0* const pPrevious = p->pPrevious;
                if (sub_000000014078AA90(pArray, (const Ref_14078AA90*)&p->tValue, &p->pKey))
                    return;
                p = pPrevious;
            }
        }
    }
};

struct Lock_14078A8C0
{
    CRITICAL_SECTION tSection;

    __forceinline ~Lock_14078A8C0() { DeleteCriticalSection(&tSection); }
};
struct Guard_14078A8C0
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Guard_14078A8C0(CRITICAL_SECTION* p) : pSection(p) { EnterCriticalSection(pSection); }
    __forceinline ~Guard_14078A8C0() { LeaveCriticalSection(pSection); }
};

struct Map_14078AB00;
typedef void (*Listener_14078A630)(Map_14078AB00* pObjects, Object_14078A3F0* pPack, int nEvent);
void sub_000000014078A3F0(Map_14078AB00* pObjects, Object_14078A3F0* pPack, int nEvent);   // 0x000000014078A3F0

struct Files_14078A630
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
    virtual void Listen(Listener_14078A630 pfnListener, void* pObject);     // 0x100
    virtual void StopListening(Listener_14078A630 pfnListener, void* pObject);   // 0x108
};
struct Registry_14078A630
{
    Files_14078A630* pFiles;                // 0x00
};

struct Array_14078B0E0;
void sub_000000014078B0E0(Array_14078B0E0* p);   // 0x000000014078B0E0
struct List_14078A8C0
{
    void* a[2];                             // 0x00

    __forceinline ~List_14078A8C0() { sub_000000014078B0E0((Array_14078B0E0*)this); }
};
struct Memory_14078A8C0
{
    void* p;                                // 0x00

    __forceinline ~Memory_14078A8C0()
    {
        if (p)
        {
            Free_14078A8C0(p);
            p = nullptr;
        }
    }
};

extern const char g_00000001416695D8[];   // 0x00000001416695D8

struct __declspec(novtable) SystemBase_14078A630
{
    virtual void Destroy(int nFlags);
    virtual Registry_14078A630* GetRegistry();   // 0x08

    Registry_14078A630* pRegistry;          // 0x08
};
static __forceinline Registry_14078A630* RegistryOf_14078A8C0(SystemBase_14078A630* p) { return p->GetRegistry(); }

// The table of texts by name with its lock, which listens to the changes of the sets of files.
struct __declspec(novtable) System_14078A630 : SystemBase_14078A630
{
    Table_14078A8C0 tTable;                 // 0x10
    Lock_14078A8C0 tLock;                   // 0x28
    bool bClearing;                         // 0x50
    int n54;                                // 0x54
    List_14078A8C0 tList;                   // 0x58
    unsigned int nThread;                   // 0x68
    Memory_14078A8C0 tMemory;               // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80

    ~System_14078A630();
};

// 0x000000014078A8C0
System_14078A630::~System_14078A630()
{
    *(const void**)this = g_00000001416695D8;
    {
        Guard_14078A8C0 tGuard(&tLock.tSection);
        bClearing = true;
        Array_14078A8C0 tValues;
        tTable.Visit(&tValues);
        for (unsigned int i = 0; i < tValues.nCount; ++i)
        {
            sub_00000001407866A0((Object_14078A3F0*)tValues.pData[i].pShared);
            sub_00000001405AD780(&tValues.pData[i], nullptr);
        }
        bClearing = false;
    }
    if (RegistryOf_14078A8C0(this)->pFiles)
        RegistryOf_14078A8C0(this)->pFiles->StopListening(sub_000000014078A3F0, this);
}
