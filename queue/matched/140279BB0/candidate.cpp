// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0 { char* pData; unsigned long long nSize, nCapacity; char aBuffer[16]; };
struct View_1400F2880 { const char* pText; unsigned long long nLength; };
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880
union Storage_14050DEF0
{
    unsigned long long nTagged;             // heap pointer | 1, or the object itself
    unsigned char aBuffer[0x48];
};
Storage_14050DEF0* sub_000000014050DEF0(Storage_14050DEF0* pThis, const Storage_14050DEF0* pOther);   // 0x000000014050DEF0
// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    String_140064800(const String_140064800& t)
    {
        sub_00000001400F2880((String_1400357E0*)this, (const View_1400F2880*)&t);
    }
    ~String_140064800()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_1404D62D0
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_1404D62D0
{
    unsigned long long aWords[10];

    Function_1404D62D0()
    {
        aWords[0] = 1;
    }
    Function_1404D62D0(const Function_1404D62D0& t)
    {
        sub_000000014050DEF0((Storage_14050DEF0*)this, (const Storage_14050DEF0*)&t);
    }
    ~Function_1404D62D0()
    {
        Handler_1404D62D0* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_1404D62D0*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_1404D62D0*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Request_1404D62D0
{
    String_140064800 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1404D62D0 tOnLoaded;           // 0xC0

    Request_1404D62D0(const char* t) : sPath(t), nPriority(100) {}
    Request_1404D62D0(const Request_1404D62D0& t) : sPath(t.sPath), nPriority(t.nPriority), tOnLoaded(t.tOnLoaded) {}
};


struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x38];
};
struct JsonDocValue
{
    char aUnk0x00[0x0E];                    // 0x00
    unsigned short nFlags;                  // 0x0E

    bool IsObject() const { return nFlags == 3; }
};
struct Object_0000000140755B80
{
    Object_0000000140755B80();   // 0x0000000140063E90
    ~Object_0000000140755B80() { Clear(); }
    void Clear();   // 0x0000000140064970
    bool sub_0000000140757D50(Request_1404D62D0 tRequest);   // 0x0000000140757D50

    JsonDocValue tValue;              // 0x00
    char aUnk0x10[0x10];                    // 0x10
    Member_0000000140064AF0 tMember;        // 0x20
};
struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + *reinterpret_cast<const unsigned int*>(this); }

    __forceinline int GetInt() const { return nInt; }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct JsonObject
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08
};
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140066420
// iblis: differs the member function with the address of its result written out
struct It
{
    JsonMember* p;

    It() {}
    It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(It o) const { return p != o.p; }
    JsonMember* operator->() const { return p; }
};
static __forceinline It Find(JsonObject* pObject, const char* szName)
{
    It tOut;
    return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName)));
}
static __forceinline It MemberEnd(JsonObject* pObject) { return It(reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }
struct DefaultAllocator
{
    const void* pVtbl;                      // 0x00
};
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
// The inlined operator new: installs the default allocator on first use.
__forceinline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)
__forceinline long Down(long volatile* p) { long n = _InterlockedExchangeAdd(p, -1); return n - 1; }
// The counts of a shared object.
struct RefCount
{
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline RefCount() : nUses(1), nWeaks(1) {}
    virtual void* Deleting(unsigned int nFlags);
    virtual void* GetDeleter();
    virtual void Destroy();
    virtual void DeleteThis();

    __forceinline bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (Down(&nUses) == 0)
        {
            Destroy();
            if (Down(&nWeaks) == 0)
                DeleteThis();
        }
    }
};
// The groups of zones that can be desecrated.
struct Zones
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Zones() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
};
// The zones with their counts, in one piece of memory.
struct SharedZones : RefCount
{
    void* Deleting(unsigned int nFlags) override;   // 0x000000014006E660
    void* GetDeleter() override;            // 0x0000000140078600
    void Destroy() override;                // 0x000000014027DB00
    void DeleteThis() override;             // 0x00000001400785D0

    Zones tZones;                           // 0x10

    __forceinline SharedZones() {}
};
static __forceinline SharedZones* MakeZones()
{
    SharedZones* p = static_cast<SharedZones*>(GetAllocator()->Alloc(sizeof(SharedZones), 0x10));
    return !p ? p : new (p) SharedZones();
}
// A shared reference; a copy of one whose object is gone is empty.
struct ZonesRef
{
    Zones* pObject;                         // 0x00
    RefCount* pRefCount;                    // 0x08

    __forceinline ZonesRef(SharedZones* p) { pRefCount = p; pObject = &p->tZones; } 
    __forceinline ZonesRef(const ZonesRef& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~ZonesRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    __forceinline void Swap(ZonesRef& t)
    {
        Zones* const pOther = t.pObject;
        t.pObject = pObject;
        pObject = pOther;
        RefCount* const pOtherCount = t.pRefCount;
        t.pRefCount = pRefCount;
        pRefCount = pOtherCount;
    }
    __forceinline ZonesRef& operator=(const ZonesRef& t)
    {
        ZonesRef(t).Swap(*this);
        return *this;
    }
};
extern ZonesRef g_0000000141D261B8;   // 0x0000000141D261B8
// iblis: differs 0x000000014027A0E0 names the reference's two halves as globals of their own; this function assigns it whole
struct Log { };
// What reads one entry of the file: the zones it adds to, and the log.
struct ReadZones
{
    Zones* pZones;                          // 0x00
    void* pLog;                             // 0x08
};
void sub_000000014027B8D0(const ReadZones* pReader, JsonValue* pValue);   // 0x000000014027B8D0
void sub_0000000140279340(void* pA, const char* szFormat, ...);   // 0x0000000140279340
__forceinline void ForEach(JsonObject* pObject, const char* szName, ReadZones tRead)
{
    It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)))
    {
        const JsonValue& tArray = t.p->value;
        for (JsonValue* p = tArray.Begin(), *pEnd = tArray.End(); p != pEnd; ++p)
            sub_000000014027B8D0(&tRead, p);
    }
}

// Reads the zones that can be desecrated in a game without a server from the file that ships with the game.
// 0x0000000140279BB0
void sub_0000000140279BB0()
{
    Object_0000000140755B80 tDocument;
    if (tDocument.sub_0000000140757D50("data/hd/global/excel/desecratedzones.json") && tDocument.tValue.IsObject())
    {
        ZonesRef tZones(MakeZones());
        char tLog{};
        ReadZones tRead = { tZones.pObject, &tLog };
        ForEach(reinterpret_cast<JsonObject*>(&tDocument.tValue), "desecrated_zones", tRead);
        g_0000000141D261B8 = tZones;
    }
    else
        sub_0000000140279340((void*)"Desecrate", "sDesecrateInitOffline - No config json document found.");
}
