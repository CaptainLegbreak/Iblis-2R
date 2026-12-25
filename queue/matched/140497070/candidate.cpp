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
// A string with a 32-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String32_140497070
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[32];                       // 0x18

    __forceinline String32_140497070(const char* szText, unsigned long long nLength)
    {
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000001Full;
        reinterpret_cast<String_1400357E0*>(this)->reserve(nLength);
        if (nLength != 0)
            memcpy(pData, szText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    __forceinline String32_140497070() : String32_140497070(nullptr, 0) {}
    __forceinline String32_140497070& operator=(String32_140497070&& tOther)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(tOther));
        return *this;
    }
};
struct Object_140495E00;
void sub_0000000140495E00(Object_140495E00* pThis);   // 0x0000000140495E00
// One licence text for each platform.
struct Licenses_140497070
{
    String32_140497070 tPc;                 // 0x000
    String32_140497070 tX1;                // 0x038
    String32_140497070 tXsx;                // 0x070
    String32_140497070 tPs4;                // 0x0A8
    String32_140497070 tPs5;                // 0x0E0
    String32_140497070 tNx;                 // 0x118

    __forceinline Licenses_140497070() {}
    __forceinline ~Licenses_140497070() { sub_0000000140495E00(reinterpret_cast<Object_140495E00*>(this)); }
    __forceinline Licenses_140497070& operator=(Licenses_140497070&& t)
    {
        tPc = static_cast<String32_140497070&&>(t.tPc);
        tX1 = static_cast<String32_140497070&&>(t.tX1);
        tXsx = static_cast<String32_140497070&&>(t.tXsx);
        tPs4 = static_cast<String32_140497070&&>(t.tPs4);
        tPs5 = static_cast<String32_140497070&&>(t.tPs5);
        tNx = static_cast<String32_140497070&&>(t.tNx);
        return *this;
    }
};
void sub_0000000140497390(void* pUnused, JsonValue& tObject, const char* szName, String_14007A040* pResult);   // 0x0000000140497390

struct Owner_140497070
{
    char aUnk0000[0x1A40];
    Licenses_140497070 tLicenses;           // 0x1A40

    __forceinline void Read(JsonValue& tObject, const char* szName, String32_140497070& tResult) { sub_0000000140497390(nullptr, tObject, szName, reinterpret_cast<String_14007A040*>(&tResult)); }
};
struct Text_140497070
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// Reads the licence texts of the platforms from a JSON text; an empty text only clears them.
// 0x0000000140497070
void sub_0000000140497070(Owner_140497070* pThis, const Text_140497070* pText)
{
    pThis->tLicenses = Licenses_140497070();
    if (pText->nSize == 0)
        return;
    Document_140758270 tDocument;
    const char* const szText = pText->pData;
    MemoryStream tMemory(szText, strlen(szText));
    EncodedInputStream tInput(tMemory);
    tDocument.ParseStream(tInput);
    pThis->Read(tDocument.tRoot, "pc", pThis->tLicenses.tPc);
    pThis->Read(tDocument.tRoot, "x1", pThis->tLicenses.tX1);
    pThis->Read(tDocument.tRoot, "xsx", pThis->tLicenses.tXsx);
    pThis->Read(tDocument.tRoot, "ps4", pThis->tLicenses.tPs4);
    pThis->Read(tDocument.tRoot, "ps5", pThis->tLicenses.tPs5);
    pThis->Read(tDocument.tRoot, "nx", pThis->tLicenses.tNx);
}
