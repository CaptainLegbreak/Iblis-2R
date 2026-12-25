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
// A file that has been read.
struct FileData
{
    int nState;                             // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
    __forceinline String_1400357E0(const char* szText);
    __forceinline unsigned long long size() const { return nSize; }
    __forceinline const char* c_str() const { return pData; }
    __forceinline bool empty() const { return nSize == 0; }
    __forceinline ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
__forceinline String_1400357E0::String_1400357E0(const char* szText) { sub_000000014005CDB0(this, szText, strlen(szText)); }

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
    tFound.p = reinterpret_cast<JsonMember*>(tObject.Begin());
    JsonMember* const pEnd = tFound.p + tObject.nSize;
    for (; tFound.p != pEnd; ++tFound.p)
        if (sub_0000000140066B50(&tName, &tFound.p->name))
            return true;
    return false;
}

struct String_14007E2E0;
String_14007E2E0* sub_000000014007E2E0(String_14007E2E0* p, String_1400357E0* q);   // 0x000000014007E2E0
// An optional text of up to 255 characters in a buffer of its own.
struct OptionalText_14007D700
{
    alignas(8) char aText[0x118];                      // 0x000, a string with a buffer of 256
    bool bHasValue;                         // 0x118

    __forceinline OptionalText_14007D700() : bHasValue(false) {}
    __forceinline OptionalText_14007D700(OptionalText_14007D700&& t)
    {
        bHasValue = t.bHasValue;
        if (bHasValue)
            sub_000000014007E2E0(reinterpret_cast<String_14007E2E0*>(this), reinterpret_cast<String_1400357E0*>(t.aText));
    }
    __forceinline ~OptionalText_14007D700() {}
};
struct Object_14007DBF0;
void sub_000000014007DBF0(Object_14007DBF0* pThis);   // 0x000000014007DBF0
struct Upsell_14007D700
{
    OptionalText_14007D700 tPhoenix;        // 0x000
    OptionalText_14007D700 tSteam;          // 0x120
    OptionalText_14007D700 tUbi;            // 0x240

    __forceinline Upsell_14007D700() {}
    __forceinline Upsell_14007D700(Upsell_14007D700&& t)
        : tPhoenix(static_cast<OptionalText_14007D700&&>(t.tPhoenix)), tSteam(static_cast<OptionalText_14007D700&&>(t.tSteam)), tUbi(static_cast<OptionalText_14007D700&&>(t.tUbi)) {}
    __forceinline ~Upsell_14007D700() { sub_000000014007DBF0(reinterpret_cast<Object_14007DBF0*>(this)); }
};
struct ValueRef
{
    const JsonValue* pValue;                // 0x00
};
void sub_000000014007D9F0(void* pUnused, const ValueRef* pObject, const char* szName, OptionalText_14007D700* pResult);   // 0x000000014007D9F0

struct Settings_140BB0CF0
{
    bool sub_0000000140BB0CF0(const String_1400357E0& tKey, String_1400357E0* pValue);   // 0x0000000140BB0CF0
    // iblis: differs the value is a string here

    char aUnk00[8];
};
struct Settings_14007D700
{
    char aUnk000000[0x50B770];
    Settings_140BB0CF0 tOverrides;          // 0x50B770
};
Settings_14007D700* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
// iblis: differs the same object, seen through the types this unit names

// Parses a text, with or without a UTF-8 byte order mark.
static __forceinline void Parse(Document_140758270& tDocument, const String_1400357E0& tText)
{
    MemoryStream tMemory(tText.c_str(), tText.size());
    EncodedInputStream tInput(tMemory);
    tDocument.ParseStream(tInput);
}
// Reads the shop texts that a setting puts in place of the usual ones, one for each platform.
// 0x000000014007D700
Upsell_14007D700 sub_000000014007D700()
{
    Upsell_14007D700 tUpsell;
    String_1400357E0 tText;
    Settings_14007D700* const pSettings = sub_0000000140B8B7B0();
    Settings_140BB0CF0& tOverrides = pSettings->tOverrides;
    tOverrides.sub_0000000140BB0CF0("upsell_override", &tText);
    if (!tText.empty())
    {
        Document_140758270 tDocument;
        Parse(tDocument, tText);
        It tFound;
        if (FindInline(tDocument.tRoot, "rotw", 4, tFound))
        {
            ValueRef tObject;
            tObject.pValue = &tFound->value;
            sub_000000014007D9F0(nullptr, &tObject, "phoenix", &tUpsell.tPhoenix);
            sub_000000014007D9F0(nullptr, &tObject, "steam", &tUpsell.tSteam);
            sub_000000014007D9F0(nullptr, &tObject, "ubi", &tUpsell.tUbi);
        }
    }
    return static_cast<Upsell_14007D700&&>(tUpsell);
}
