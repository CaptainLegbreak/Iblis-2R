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
bool sub_000000014086C840(const FileData** ppFile)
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
