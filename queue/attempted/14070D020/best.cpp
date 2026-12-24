// iblis: std:c++17
struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + *reinterpret_cast<const unsigned int*>(this); }

    __forceinline int GetInt() const { return nInt; }
    __forceinline bool IsString() const { return (nFlags >> 10) & 1; }
    __forceinline const char* GetString() const
    {
        return (nFlags & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull);
    }
    __forceinline bool IsInt() const { return (nFlags >> 5) & 1; }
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
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140069470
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
static __forceinline It FindAt(JsonObject* pObject, const char* szName, It& tOut) { return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName))); }
static __forceinline It MemberEnd(JsonObject* pObject) { return It(reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_14070D020
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0xA0];                     // 0x18
};
String_14070D020* sub_0000000140111C30(String_14070D020* pString, const String_14070D020* pOther);   // 0x0000000140111C30
// iblis: differs the same function, seen through the types this unit names
struct Text_14070D020 : String_14070D020
{
    Text_14070D020(const char* pText);     // 0x0000000140069D50
    ~Text_14070D020()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_14070D020
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_14070D020
{
    unsigned long long aWords[9];

    void Clear()
    {
        Handler_14070D020* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_14070D020*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_14070D020*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
Function_14070D020* sub_000000014057C900(Function_14070D020* pThis, const Function_14070D020* pOther);   // 0x000000014057C900
// iblis: differs the same function, seen through the types this unit names

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    __forceinline bool TryAdd(long& nCount)
    {
        const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
        return false;
    }
    bool IncrefNz()
    {
        _ReadWriteBarrier();                // an atomic load
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                break;
            nCount = nOld;
        }
        return nCount != 0;
    }
};

// A shared reference to a resource; a copy is taken only while the resource is still alive.
struct Handle_14070D020
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_14070D020() : pObject(nullptr), pRefCount(nullptr) {}
    __forceinline bool Acquire()
    {
        if (pRefCount)
            return pRefCount->IncrefNz();
        return true;
    }
    Handle_14070D020(const Handle_14070D020& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (!Acquire())
            pObject = nullptr;
    }
    __forceinline ~Handle_14070D020()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct LoadRequest;
void sub_0000000140066270(LoadRequest* pThis);   // 0x0000000140066270
// iblis: differs the same function, seen through the types this unit names

// A request to load one file: its path, a priority and what to call once it is loaded.
struct LoadRequest
{
    String_14070D020 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14070D020 tOnLoaded;           // 0xC0

    __forceinline LoadRequest(const LoadRequest& t)
    {
        sub_0000000140111C30(&sPath, &t.sPath);
        nPriority = t.nPriority;
        sub_000000014057C900(&tOnLoaded, &t.tOnLoaded);
    }
    __forceinline ~LoadRequest() { sub_0000000140066270(this); }
};

struct LoadRequest_14070D020
{
    Text_14070D020 sPath;                   // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14070D020 tOnLoaded;           // 0xC0

    __forceinline LoadRequest_14070D020(const char* t) : sPath(t)
    {
        nPriority = 100;
        tOnLoaded.aWords[0] = 1;
    }
    __forceinline ~LoadRequest_14070D020() { tOnLoaded.Clear(); }
};
struct Array_70DF20;
// noalias (non-original): link-time code generation knew that it touches nothing but what it is given.
void sub_000000014070DF20(Array_70DF20* pThis, Handle_14070D020* pSource);   // 0x000000014070DF20
// iblis: differs the same function, seen through the types this unit names
__declspec(noalias) Handle_14070D020 sub_0000000140590C70(LoadRequest tRequest);   // 0x0000000140590C70
// iblis: differs the same function, seen through the types this unit names
// Taking the request by value at each step makes a copy of its own.
static __forceinline Handle_14070D020 Start(LoadRequest tRequest) { return sub_0000000140590C70(tRequest); }
static __forceinline Handle_14070D020 Load(LoadRequest tRequest) { return Start(tRequest); }
static __forceinline void PushBack(Array_70DF20& tArray, const Handle_14070D020& t) { Handle_14070D020 tHandle(t); sub_000000014070DF20(&tArray, &tHandle); }
struct ObjectRef { JsonObject* pObject; };
struct Reader_14070D020
{
    const ObjectRef& tObject;               // 0x00
    Array_70DF20& tHandles;                 // 0x08
};

// Asks for every file that the list names and keeps the handles.
// 0x000000014070D020
void sub_000000014070D020(const Reader_14070D020* pThis)
{
    It t = Find(pThis->tObject.pObject, "overlays");
    JsonObject* const pHere = pThis->tObject.pObject;
    if (!(t == MemberEnd(pHere)) && t->value.nFlags == 4)
    {
        for (JsonValue* p = t->value.Begin(), *pEnd = p + *reinterpret_cast<const unsigned int*>(&t->value); p != pEnd; ++p)
        {
            if (p->nFlags != 3)
                continue;
            JsonObject* const pEntry = reinterpret_cast<JsonObject*>(p);
            It tName = Find(pEntry, "filename");
            if (!(tName == MemberEnd(pEntry)) && tName->value.IsString())
            {
                LoadRequest_14070D020 tRequest(tName->value.GetString());
                Handle_14070D020 tHandle = Load(reinterpret_cast<const LoadRequest&>(tRequest));
                PushBack(pThis->tHandles, tHandle);
            }
        }
    }
}
