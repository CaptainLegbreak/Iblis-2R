// iblis: std:c++17
// Makes the login session's other subscription object and files it, under its class's id, in the owner's table.
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p);
};
struct DefaultAllocator { const void* pVtbl; };
extern const char g_000000014169B820[];     // 0x000000014169B820
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares it this way itself
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long, void* p) noexcept { return p; }

struct _RTL_CRITICAL_SECTION { void* a00[5]; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Vector_14106FF30
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    void* pEnd;                             // 0x10

    Vector_14106FF30() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
};
struct Source_1410A0F20;
// The base: subscribes to the events of its owner when it is made.
struct Session_1410A0F20   // vtable 0x00000001416D2860
{
    virtual void* Destroy(unsigned int nFlags);   // 0x00000001410643D0
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;

    Source_1410A0F20* pOwner;               // 0x08
    Vector_14106FF30 tRemovers;             // 0x10

    __forceinline Session_1410A0F20(Source_1410A0F20* pSource) : pOwner(pSource) { Subscribe(); }
    void Subscribe();   // 0x00000001410A0F20
};

extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
// A generated protobuf message.
struct Message_140BBDB00
{
    const void* pVtbl;                      // 0x00
    void* pUnknown;                         // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    int nValue;                             // 0x18

    __forceinline Message_140BBDB00() : pVtbl(g_00000001416DE3E8), pUnknown(nullptr), nCachedSize(0), nValue(0) { memset(&nHasBits, 0, sizeof(nHasBits)); }
};
struct String_140BBDB00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18

    String_140BBDB00()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
    }
};
struct Table_140BBDB00
{
    unsigned long long nBucketCount;        // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Table_140BBDB00() { nBucketCount = 8; nSize = 0; pBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct Mutex_140BBDB00
{
    _RTL_CRITICAL_SECTION t;                // 0x00

    __forceinline Mutex_140BBDB00() { InitializeCriticalSection(&t); } 
};
struct Subscription_140BBDB00 : Session_1410A0F20   // vtable 0x00000001416D0688
{
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141073D60
    void Slot1() override;   // 0x0000000141073E90
    void Slot2() override;   // 0x0000000141074000

    Message_140BBDB00 tMessage;             // 0x28
    String_140BBDB00 tText;                 // 0x48
    bool b70;                               // 0x70
    Vector_14106FF30 tValues;               // 0x78
    Mutex_140BBDB00 tFirstLock;             // 0x90
    int nFirst = 0;                         // 0xB8
    Table_140BBDB00 tFirst;                 // 0xC0
    Mutex_140BBDB00 tSecondLock;            // 0xE0
    int nSecond = 0;                        // 0x108
    Table_140BBDB00 tSecond;                // 0x110
    Mutex_140BBDB00 tThirdLock;             // 0x130
    int nThird = 0;                         // 0x158
    Table_140BBDB00 tThird;                 // 0x160
    Mutex_140BBDB00 tListLock;              // 0x180
    Vector_14106FF30 tList;                 // 0x1A8

    __forceinline Subscription_140BBDB00(Source_1410A0F20* pSource) : Session_1410A0F20(pSource), b70(false) {}
};

struct Entry_140BBDED0
{
    unsigned long long nKey;                // 0x00
    void* pValue;                           // 0x08
};
struct Owned_140BBDB00
{
    unsigned long long nKey;                // 0x00
    Subscription_140BBDB00* p;              // 0x08

    Owned_140BBDB00(unsigned long long n, Subscription_140BBDB00* pNew) : nKey(n), p(pNew) {}
    ~Owned_140BBDB00()
    {
        if (p)
            p->Destroy(1);
    }
};
struct Node_140BBDED0;
struct Iterator_140BBDED0
{
    Node_140BBDED0* pNode;                  // 0x00
    Node_140BBDED0** ppBucket;              // 0x08
    Node_140BBDED0** ppEnd;                 // 0x10

    Iterator_140BBDED0(Node_140BBDED0* p, Node_140BBDED0** pp, Node_140BBDED0** ppE) : pNode(p), ppBucket(pp), ppEnd(ppE) {}
};
struct InsertResult_140BBDED0
{
    Iterator_140BBDED0 tIt;                 // 0x00
    bool bInserted;                         // 0x18

    InsertResult_140BBDED0(const Iterator_140BBDED0& it, bool b) : tIt(it), bInserted(b) {}
};
struct Map_140BBDED0
{
    unsigned long long nBuckets;            // 0x00
    Node_140BBDED0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    InsertResult_140BBDED0 Insert(Entry_140BBDED0&& tEntry);   // 0x0000000140BBDED0
};
struct Source_1410A0F20
{
    char unk0x00[0x38];
    Map_140BBDED0 tParts;                   // 0x38
};
extern unsigned long long g_00000001418AD858;   // 0x00000001418AD858

inline Subscription_140BBDB00* Make(Source_1410A0F20* pSource)
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(Subscription_140BBDB00), 16);
    if (pMemory)
        return new (pMemory) Subscription_140BBDB00(pSource);
    return nullptr;
}

// 0x0000000140BBDB00
void sub_0000000140BBDB00(Source_1410A0F20* pThis)
{
    Map_140BBDED0& tParts = pThis->tParts;
    Subscription_140BBDB00* const pNew = Make(pThis);
    Owned_140BBDB00 tEntry(g_00000001418AD858, pNew);
    tParts.Insert(reinterpret_cast<Entry_140BBDED0&&>(tEntry));
}
