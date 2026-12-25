extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// RapidJSON (MIT), as much of it as this function uses.
struct JsonValue
{
    union { int nInt; unsigned int nSize; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + nSize; }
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
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const char* szName);   // 0x0000000140066420
// iblis: differs the member function with the address of its result written out
struct It
{
    JsonMember* p;                          // 0x00

    __forceinline It() {}
    __forceinline It(JsonMember* q) : p(q) {}
    __forceinline It(const It& o) : p(o.p) {}
    __forceinline bool operator==(const It& o) const { return p == o.p; }
    __forceinline bool operator!=(It o) const { return p != o.p; }
    __forceinline JsonMember* operator->() const { return p; }
};
static __forceinline It Find(const void* pObject, const char* szName)
{
    It tOut;
    return It(*reinterpret_cast<It*>(FindMember((JsonObject*)pObject, &tOut.p, szName)));
}
static __forceinline It MemberEnd(const void* p) { JsonObject* pObject = (JsonObject*)p; return It(reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }

// RapidJSON's stream over a buffer, and the one that skips a UTF-8 byte order mark on top of it.
struct MemoryStream
{
    const char* pSource;                    // 0x00
    const char* pBegin;                     // 0x08
    const char* pEnd;                       // 0x10
    unsigned long long nSize;               // 0x18

    MemoryStream(const char* p, unsigned long long n) : pSource(p), pBegin(p), pEnd(p + n), nSize(n) {}
    char Peek() const { return pSource == pEnd ? '\0' : *pSource; }
    char Take() { return pSource == pEnd ? '\0' : *pSource++; }
};
struct EncodedInputStream
{
    MemoryStream& tStream;                  // 0x00

    EncodedInputStream(MemoryStream& t) : tStream(t)
    {
        if (static_cast<unsigned char>(tStream.Peek()) == 0xEF)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBB)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBF)
            tStream.Take();
    }
};
struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0

    char aData[0x30];
};
struct Document_140758270
{
    JsonValue tRoot;                        // 0x00
    char aUnk10[0x10];                      // 0x10
    Member_0000000140064AF0 tStack;         // 0x20
    int nParseError;                        // 0x50
    unsigned long long nErrorOffset;        // 0x58

    Document_140758270();   // 0x0000000140063E90
    __forceinline ~Document_140758270() { Clear(); }
    void Clear();   // 0x0000000140064970
    Document_140758270& ParseStream(EncodedInputStream& tInput);   // 0x0000000140758270
    __forceinline bool HasParseError() const { return nParseError != 0; }
};
// A file that has been read.
struct FileData
{
    // The engine's atomic load: a plain read that the compiler may not move other reads across. The original keeps the read
    // in a register of its own (0x14058879F mov r8d, [rax]; cmp r8d, 3) where a plain read is folded into the comparison;
    // std::atomic<int> gives the same instructions but other stack slots (12 bytes).
    __forceinline int GetState() const { const int n = nState; _ReadWriteBarrier(); return n; }
    int nState;                // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

class RefCount_140066540
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

extern "C" int memcmp(const void*, const void*, unsigned long long);
static __forceinline unsigned int Len(const JsonValue* p) { return p->nFlags & 0x1000 ? 13 - ((const signed char*)p)[13] : p->nSize; }
static __forceinline const char* Dat(const JsonValue* p) { return p->nFlags & 0x1000 ? (const char*)p : (const char*)p->Begin(); }
// 0x0000000140066B50
static __declspec(noinline) bool sub_0000000140066B50(const JsonValue* pLeft, const JsonValue* pRight)
{
    unsigned int nLength = Len(pLeft);
    if (nLength != Len(pRight))
        return false;
    const char* pLeftData = Dat(pLeft);
    const char* pRightData = Dat(pRight);
    if (pLeftData == pRightData)
        return true;
    return memcmp(pLeftData, pRightData, nLength) == 0;
}

// A name that points at a literal.
struct NameRef : JsonValue
{
    __forceinline NameRef(const char* szName, unsigned int nLength) : JsonValue()
    {
        nFlags = 0x405;
        unsigned long long& nPointer = *reinterpret_cast<unsigned long long*>(an08);
        nPointer = (nPointer & 0xFFFF000000000000ull) | (unsigned long long)szName;
        nSize = nLength;
    }
};
// RapidJSON's FindMember, inlined here.
static __forceinline bool FindInline(const JsonValue& tObject, const char* szName, unsigned int nLength, It& tFound)
{
    const NameRef tName(szName, nLength);
    tFound.p = reinterpret_cast<JsonMember*>(tObject.Begin());
    JsonMember* const pEnd = tFound.p + tObject.nSize;
    for (; tFound.p != pEnd; ++tFound.p)
        if (sub_0000000140066B50(&tName, &tFound.p->name))
        {
            return true;
        }
    return false;
}

struct Registry_14050DC70
{
    unsigned int create();   // 0x000000014050DC70
    // iblis: differs entt's registry, as much of it as this function uses

    char aUnk00[0x68];
};
struct Scene_140588770
{
    char aUnk00[8];
    Registry_14050DC70 tRegistry;           // 0x008
    void* pOwner;                           // 0x070
    char aUnk78[0xB0];
    char volatile bLoaded;                  // 0x128

    __forceinline void SetLoaded() { _InterlockedExchange8(&bLoaded, 1); }
};
struct ScenePtr_140588770
{
    Scene_140588770* pObject;               // 0x00
    RefCount_140066540* pRefCount;          // 0x08

    ScenePtr_140588770(const ScenePtr_140588770&);
    __forceinline ~ScenePtr_140588770()
    {
        RefCount_140066540* const p = pRefCount;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            const long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
};

// A callable that lives in its slot, or behind the slot's pointer when bit 0 is set.
struct Callable_140588770
{
    virtual void Destroy(int nFlags);
    virtual void Call(void* const& pOwner, const JsonValue* const& pValue);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    __forceinline bool IsHeap() const { return nValue & 1; }
    __forceinline Callable_140588770* Heap() const { return reinterpret_cast<Callable_140588770*>(nValue & ~1ull); }

    __forceinline Callable_140588770* Get(const Tagged14005F1C0* pSelf) const { return IsHeap() ? Heap() : reinterpret_cast<Callable_140588770*>(const_cast<Tagged14005F1C0*>(pSelf)); }
    __forceinline explicit operator bool() const { return Get(this) != nullptr; }
};
extern Tagged14005F1C0 g_0000000141AD0B88;   // 0x0000000141AD0B88

void sub_0000000140674FD0(Registry_14050DC70* pRegistry, const JsonValue* pRoot, void* pOwner);   // 0x0000000140674FD0
void sub_0000000140692510(Scene_140588770* pScene, const JsonValue* pRoot);   // 0x0000000140692510

static __forceinline void ReportDependencies(Scene_140588770* const& pScene, const JsonValue& tRoot)
{
    unsigned long long n = g_0000000141AD0B88.nValue;
    const Tagged14005F1C0& t = reinterpret_cast<const Tagged14005F1C0&>(n);
    if (t)
    {
        It tFound;
        if (FindInline(tRoot, "dependencies", 12, tFound) && tFound->value.nFlags == 3)
        {
            const JsonValue* pValue = &tFound->value;
            void* const pOwner = pScene->pOwner;
            t.Get(&g_0000000141AD0B88)->Call(pOwner, pValue);
        }
    }
}
static __forceinline bool Load(Scene_140588770* const& pScene, const FileData* const& pFile)
{
    if (pFile->GetState() != 3)
        return false;
    Document_140758270 tDocument;
    {
        const char* const pData = pFile->pData;
        const unsigned long long nSize = pFile->nSize;
        MemoryStream tMemory(pData, nSize);
        EncodedInputStream tInput(tMemory);
        tDocument.ParseStream(tInput);
    }
    if (!tDocument.HasParseError())
    {
    sub_0000000140674FD0(&pScene->tRegistry, &tDocument.tRoot, pScene->pOwner);
    ReportDependencies(pScene, tDocument.tRoot);
    sub_0000000140692510(pScene, &tDocument.tRoot);
    return true;
    }
    return false;
}
// Fills a scene from its JSON file, or gives it one empty entity when the file is missing or has an error.
// 0x0000000140588770
void sub_0000000140588770(ScenePtr_140588770 tScene, const FileData** ppFile)
{
    if (!Load(tScene.pObject, *ppFile))
        tScene.pObject->tRegistry.create();
    tScene.pObject->SetLoaded();
}
