// iblis: std:c++17
#include <new>
#include <cstring>
#include <atomic>
// 0x14086C840's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14086C840 {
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
    int nState;                             // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline String_1400357E0& operator=(const char* szText)
    {
        return assign(szText, *szText ? strlen(szText) : 0);
    }
};
struct Item_1408766F0
{
    unsigned int n00;                     // 0x00
    String_1400357E0 tFile;                 // 0x08
};
Item_1408766F0* sub_00000001408766F0(void* pThis, const unsigned int& nKey);   // 0x00000001408766F0
unsigned int sub_0000000140279320(const char* szText, unsigned int n00);   // 0x0000000140279320
static __forceinline unsigned int Hash(const char* szText, unsigned int n00)
{
    return *szText ? sub_0000000140279320(szText + 1, (n00 ^ (unsigned char)*szText) * 0x1000193) : n00;
}
bool sub_0000000140066B50(const JsonValue* pLeft, const JsonValue* pRight);   // 0x0000000140066B50
// iblis: differs the strings are under the type this unit names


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
    JsonMember* const pEnd = MemberEnd(&tObject).p;
    for (JsonMember* p = reinterpret_cast<JsonMember*>(tObject.Begin()); p != pEnd; ++p)
        if (sub_0000000140066B50(&tName, &p->name))
        {
            tFound.p = p;
            return true;
        }
    return false;
}
static __forceinline const char* GetText(const JsonValue& t)
{
    return t.nFlags & 0x1000 ? reinterpret_cast<const char*>(&t) : reinterpret_cast<const char*>(t.Begin());
}

// Reads which effect file goes with each footprint from a JSON file; false when the text has an error or no parameters.
// 0x000000014086C840
static __declspec(noinline) bool sub_000000014086C840(const FileData** ppFile)
{
    Document_140758270 tDocument;
    {
        const char* const pData = (*ppFile)->pData;
        const unsigned long long nSize = (*ppFile)->nSize;
        MemoryStream tMemory(pData, nSize);
        EncodedInputStream tInput(tMemory);
        tDocument.ParseStream(tInput);
    }
    if (tDocument.HasParseError())
        return false;
    It tParameters;
    if (!FindInline(tDocument.tRoot, "parameters", 10, tParameters))
        return false;
    const JsonValue* p = tParameters->value.Begin();
    const JsonValue* const pEnd = p + tParameters->value.nSize;
    for (; p != pEnd; ++p)
    {
        const char* szFile = "";
        const char* szFootprint = "";
        const It tFootprint = Find(p, "footprintId");
        if (tFootprint != MemberEnd(p))
            szFootprint = GetText(tFootprint->value);
        const It tFile = Find(p, "vfxFile");
        if (tFile != MemberEnd(p))
            szFile = GetText(tFile->value);
        const unsigned int n00 = Hash(szFootprint, 0x811C9DC5);
        const unsigned int nKey = n00;
        Item_1408766F0* const pItem = sub_00000001408766F0(nullptr, nKey);
        pItem->n00 = n00;
        String_1400357E0& tTo = pItem->tFile;
        tTo.assign(szFile, *szFile ? strlen(szFile) : 0);
    }
    return true;
}
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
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
struct Handler_14086CAF0
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_14086CAF0
{
    unsigned long long aWords[10];

    Function_14086CAF0() { aWords[0] = 1; }
    ~Function_14086CAF0()
    {
        Handler_14086CAF0* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_14086CAF0*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_14086CAF0*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    bool IncrefNz()
    {
        int nCount = nUses.load();
        while (nCount != 0)
        {
            if (nUses.compare_exchange_strong(nCount, nCount + 1))
                return true;
        }
        return false;
    }
};

// A shared reference to a resource; a copy is taken only while the resource is still alive.
struct Handle_14086CAF0
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_14086CAF0(const Handle_14086CAF0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_14086CAF0()
    {
        if (pRefCount && pRefCount->nUses.fetch_sub(1) == 1)
        {
            RefCount_00000001407D5F40* pCount = pRefCount;
            pCount->Destroy();
            const int nLeft = pCount->nWeaks.fetch_sub(1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Request_14086CAF0;

// What a load returns: the resource and a flag.
struct Loaded_14074A160
{
    Handle_14086CAF0 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_140749CE0
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_14074A160 Load(const Request_14086CAF0& tRequest, int nMode);   // 0x000000014074A160
    __forceinline Handle_14086CAF0 LoadNow(const Request_14086CAF0& tRequest)
    {
        const Loaded_14074A160 tLoaded = Load(tRequest, 0);
        return tLoaded.tResource;
    }
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0
__forceinline Loader_140749CE0* GetLoader() { return static_cast<Loader_140749CE0*>(((void*)sub_0000000140749CE0())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_14086CAF0
{
    String_140064800 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14086CAF0 tOnLoaded;           // 0xC0

    Request_14086CAF0(const char* t) : sPath(t), nPriority(100) {}
};

__forceinline unsigned char call_14086C840(const Handle_14086CAF0* a0) { return (unsigned char)callee_14086C840::sub_000000014086C840((const callee_14086C840::FileData**)a0); }

// 0x000000014086CAF0
bool sub_000000014086CAF0()
{
    Request_14086CAF0 tRequest("data/hd/global/FootprintDecals.json");
    const Handle_14086CAF0 tResource(GetLoader()->LoadNow(tRequest));
    return call_14086C840(&tResource) != 0;
}
