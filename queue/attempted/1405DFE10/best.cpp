#include <atomic>
#include <cstring>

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
// Parses a text, with or without a UTF-8 byte order mark.
static __forceinline void Parse(Document_140758270& tDocument, const char* pData, unsigned long long nSize)
{
    MemoryStream tMemory(pData, nSize);
    EncodedInputStream tInput(tMemory);
    tDocument.ParseStream(tInput);
}
// A file that has been read.
struct FileData
{
    std::atomic<int> nState;                             // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_00000001407D5F40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct Handle_1405DFCB0
{
    FileData* pObject;                      // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_1405DFCB0(const Handle_1405DFCB0& t);
    __forceinline ~Handle_1405DFCB0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_00000001407D5F40* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};
Handle_1405DFCB0 sub_00000001405DFCB0();   // 0x00000001405DFCB0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the length as a plain number
struct String_000000014005D040;
String_000000014005D040* sub_000000014005D040(String_000000014005D040* pString, String_000000014005D040* pOther);   // 0x000000014005D040
struct String_14007A040
{
    char aData[0x28];

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// Strings with a buffer of their own; the capacity's top bit marks that buffer.
struct Text32
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[32];                       // 0x18

    Text32(const char* szText);   // 0x0000000140142F00
    // iblis: differs a constructor here
    __forceinline ~Text32()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Text16
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline Text16(Text32&& t) { sub_000000014005D040(reinterpret_cast<String_000000014005D040*>(this), reinterpret_cast<String_000000014005D040*>(&t)); }
    __forceinline ~Text16()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
static __forceinline Text16 MakeText(const char* szText) { return Text16(Text32(szText)); }

// A sound node, held by reference.
struct SharedPtr_1404D9940
{
    void* pObject;                          // 0x00
    void* pRefCount;                        // 0x08
};
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940
struct Nodes_1405DFE10
{
    SharedPtr_1404D9940* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: not owned
    unsigned long long aLocal[6];           // 0x18

    __forceinline ~Nodes_1405DFE10()
    {
        sub_00000001404D9940(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Name_1405DFE10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: not owned
    char aBuffer[0x20];                     // 0x18

    __forceinline ~Name_1405DFE10()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
// A sound channel.
struct Element_1405E21C0
{
    Name_1405DFE10 tId;                     // 0x00
    Nodes_1405DFE10 tNodes;                 // 0x38
    unsigned int nId;                       // 0x80
    unsigned int nParentId;                 // 0x84
    unsigned long long unk0x88;             // 0x88
    float fVolume;                          // 0x90
    float unk0x94;                          // 0x94
};
void sub_00000001405E21C0(Element_1405E21C0* pFirst, Element_1405E21C0* pLast);   // 0x00000001405E21C0
struct Channels_1405DFE10
{
    Element_1405E21C0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline void clear()
    {
        if (nSize)
        {
            sub_00000001405E21C0(pData, pData + nSize);
            nSize = 0;
        }
    }
    __forceinline void pop_back()
    {
        --nSize;
        pData[nSize].~Element_1405E21C0();
    }
};
extern Channels_1405DFE10 g_0000000141997420;   // 0x0000000141997420
Element_1405E21C0* sub_00000001405E1770();   // 0x00000001405E1770

double GetDouble(const JsonValue* pValue);   // 0x00000001400C4D20
// iblis: differs a plain function here
static __forceinline unsigned int GetLength(const JsonValue* p) { return p->nFlags & 0x1000 ? 13 - reinterpret_cast<const signed char*>(p)[13] : p->nSize; }
static __forceinline const char* GetData(const JsonValue* p) { return p->nFlags & 0x1000 ? reinterpret_cast<const char*>(p) : reinterpret_cast<const char*>(p->Begin()); }

// The verified body of 0x0000000140066B50, here because the caller was compiled knowing it (LTCG).
// Compares two small-buffer strings for equality: lengths first, then the same buffer, then the bytes.
// 0x0000000140066B50
static __declspec(noinline) bool sub_0000000140066B50(const JsonValue* pLeft, const JsonValue* pRight)
{
    const unsigned int nLength = GetLength(pLeft);
    if (nLength != GetLength(pRight))
        return false;
    const char* const pLeftData = GetData(pLeft);
    const char* const pRightData = GetData(pRight);
    if (pLeftData == pRightData)
        return true;
    return memcmp(pLeftData, pRightData, nLength) == 0;
}

struct ValueRef
{
    const JsonValue* pValue;                // 0x00
};
bool sub_00000001405E18E0(Element_1405E21C0* pChannel, const ValueRef* pNodes);   // 0x00000001405E18E0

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
static __forceinline It FindMemberInline(const JsonValue& tObject, const char* szName, unsigned int nLength)
{
    const NameRef tName(szName, nLength);
    It t(reinterpret_cast<JsonMember*>(tObject.Begin()));
    for (; t != MemberEnd(&tObject); ++t.p)
        if (sub_0000000140066B50(&tName, &t.p->name))
            break;
    return t;
}
static __forceinline const char* GetText(const JsonValue& t)
{
    return t.nFlags & 0x1000 ? reinterpret_cast<const char*>(&t) : reinterpret_cast<const char*>(t.Begin());
}
static __forceinline bool IsString(const JsonValue& t) { return (t.nFlags >> 10) & 1; }
static __forceinline unsigned int Hash(const char* szText)
{
    unsigned int nHash = 0x811C9DC5;
    while (const unsigned char c = *szText++)
        nHash = (c ^ nHash) * 0x1000193;
    return nHash;
}
static __forceinline bool ReadText(const JsonValue* pObject, const char* szName, Name_1405DFE10& tResult)
{
    const It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)) && IsString(t.p->value))
    {
        reinterpret_cast<String_14007A040&>(tResult).MoveFrom(reinterpret_cast<String_14007A040&>(static_cast<Text16&&>(MakeText(GetText(t.p->value)))));
        return true;
    }
    sub_00000001400648B0(reinterpret_cast<String_1400357E0*>(&tResult), nullptr, 0);
    return false;
}
static __forceinline float ReadFloat(const JsonValue* pObject, const char* szName, float fElse)
{
    const It t = Find(pObject, szName);
    return !(t == MemberEnd(pObject)) ? static_cast<float>(GetDouble(&t.p->value)) : fElse;
}

// Loads the sound channels from their file; false when it can't be read.
// 0x00000001405DFE10
bool sub_00000001405DFE10()
{
    g_0000000141997420.clear();
    Handle_1405DFCB0 tFile = sub_00000001405DFCB0();
    const FileData* const pFile = tFile.pObject;
    if (pFile->nState.load() != 3)
        return false;
    Document_140758270 tDocument;
    Parse(tDocument, pFile->pData, pFile->nSize);
    if (tDocument.HasParseError() || tDocument.tRoot.nFlags != 3)
        return false;
    const It tChannels = FindMemberInline(tDocument.tRoot, "channels", 8);
    if (tChannels == MemberEnd(&tDocument.tRoot))
        return false;
    const JsonValue* p = tChannels->value.Begin();
    const JsonValue* const pEnd = p + tChannels->value.nSize;
    for (; p != pEnd; ++p)
    {
        Element_1405E21C0* const pChannel = sub_00000001405E1770();
        if (!ReadText(p, "id", pChannel->tId))
        {
            g_0000000141997420.pop_back();
            continue;
        }
        pChannel->nId = Hash(pChannel->tId.pData);
        pChannel->fVolume = ReadFloat(p, "volume", 1.0f);
        const It tParent = FindMemberInline(*p, "parentid", 8);
        if (tParent != MemberEnd(p))
            pChannel->nParentId = Hash(GetText(tParent.p->value));
        const It tNodes = FindMemberInline(*p, "nodes", 5);
        if (tNodes != MemberEnd(p))
        {
            ValueRef tValue;
            tValue.pValue = &tNodes.p->value;
            if (!sub_00000001405E18E0(pChannel, &tValue))
                return false;
        }
    }
    return true;
}
