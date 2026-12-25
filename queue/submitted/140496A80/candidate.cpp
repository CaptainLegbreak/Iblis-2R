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
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
// A string with a 1024-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String1024_140496A80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x400];                    // 0x18

    __forceinline String1024_140496A80(const char* szText, unsigned long long nLength)
    {
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        nCapacity = 0x80000000000003FFull;
        reinterpret_cast<String_1400357E0*>(this)->reserve(nLength);
        if (nLength != 0)
            memcpy(pData, szText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    __forceinline String1024_140496A80() : String1024_140496A80(nullptr, 0) {}
    __forceinline String1024_140496A80& operator=(String1024_140496A80&& tOther)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(tOther));
        return *this;
    }
};
// One platform's link and its two switches.
struct Link_140496A80
{
    String1024_140496A80 tUri;             // 0x000
    bool bIsUrl;                            // 0x418
    bool bAttachBNetId;                     // 0x419

    __forceinline Link_140496A80() : bIsUrl(false), bAttachBNetId(false) {}
    __forceinline Link_140496A80& operator=(Link_140496A80&& t)
    {
        tUri = static_cast<String1024_140496A80&&>(t.tUri);
        bIsUrl = t.bIsUrl;
        bAttachBNetId = t.bAttachBNetId;
        return *this;
    }
};
struct Object_140495D10;
void sub_0000000140495D10(Object_140495D10* pThis);   // 0x0000000140495D10
// One entry for each platform.
struct Links_140496A80
{
    Link_140496A80 tPc;                  // 0x0000
    Link_140496A80 tX1;                  // 0x0420
    Link_140496A80 tXsx;                 // 0x0840
    Link_140496A80 tPs4;                 // 0x0C60
    Link_140496A80 tPs5;                 // 0x1080
    Link_140496A80 tNx;                  // 0x14A0

    __forceinline Links_140496A80() {}
    __forceinline ~Links_140496A80() { sub_0000000140495D10(reinterpret_cast<Object_140495D10*>(this)); }
    __forceinline Links_140496A80& operator=(Links_140496A80&& t)
    {
        tPc = static_cast<Link_140496A80&&>(t.tPc);
        tX1 = static_cast<Link_140496A80&&>(t.tX1);
        tXsx = static_cast<Link_140496A80&&>(t.tXsx);
        tPs4 = static_cast<Link_140496A80&&>(t.tPs4);
        tPs5 = static_cast<Link_140496A80&&>(t.tPs5);
        tNx = static_cast<Link_140496A80&&>(t.tNx);
        return *this;
    }
};
void sub_0000000140496EE0(void* pUnused, JsonValue& tObject, const char* szName, Link_140496A80* pResult);   // 0x0000000140496EE0
// iblis: differs the object and the result are under the types this unit names

struct Owner_140496A80
{
    char aUnk0000[0x180];
    Links_140496A80 tLinks;           // 0x0180

    __forceinline void Read(JsonValue& tObject, const char* szName, Link_140496A80& tResult) { sub_0000000140496EE0(nullptr, tObject, szName, &tResult); }
};
struct Text_140496A80
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// Reads the link of each platform from a JSON text; an empty text only clears them.
// 0x0000000140496A80
void sub_0000000140496A80(Owner_140496A80* pThis, const Text_140496A80* pText)
{
    pThis->tLinks = Links_140496A80();
    if (pText->nSize == 0)
        return;
    Document_140758270 tDocument;
    const char* const szText = pText->pData;
    MemoryStream tMemory(szText, strlen(szText));
    EncodedInputStream tInput(tMemory);
    tDocument.ParseStream(tInput);
    pThis->Read(tDocument.tRoot, "pc", pThis->tLinks.tPc);
    pThis->Read(tDocument.tRoot, "x1", pThis->tLinks.tX1);
    pThis->Read(tDocument.tRoot, "xsx", pThis->tLinks.tXsx);
    pThis->Read(tDocument.tRoot, "ps4", pThis->tLinks.tPs4);
    pThis->Read(tDocument.tRoot, "ps5", pThis->tLinks.tPs5);
    pThis->Read(tDocument.tRoot, "nx", pThis->tLinks.tNx);
}
