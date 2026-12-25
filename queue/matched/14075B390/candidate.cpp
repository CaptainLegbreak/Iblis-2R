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
    Document_140758270& sub_00000001407568C0();   // 0x00000001407568C0
    __forceinline bool HasParseError() const { return nParseError != 0; }
};
// A file that has been read.
struct FileData
{
    int nState;                             // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};
struct _RTL_SRWLOCK_STUB;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);

extern _RTL_SRWLOCK_STUB g_0000000141D3AED0;   // 0x0000000141D3AED0
// Holds the lock while it lives.
struct Lock_14075B390
{
    _RTL_SRWLOCK_STUB* pLock;                    // 0x00

    __forceinline Lock_14075B390(_RTL_SRWLOCK_STUB* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~Lock_14075B390() { ReleaseSRWLockExclusive(pLock); }
};

struct Owner_140758E30;
struct Entry_140758E30
{
    char aUnk00[0x8];
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};
Entry_140758E30* sub_0000000140758E30(Owner_140758E30* pOwner, const char* pName, bool bIgnoreCase);   // 0x0000000140758E30
// iblis: differs the archive and the entry are under the types this unit names

// The document, made on first use.
__forceinline Document_140758270& GetDocument_14075B390()
{
    static Document_140758270 s_tDocument;
    return s_tDocument;
}

struct Reader_14075B390
{
    const char** ppName;                    // 0x00
};

static __forceinline bool Load_14075B390(const char* pData, unsigned long long nSize)
{
    Document_140758270& tDocument = GetDocument_14075B390();
    MemoryStream tMemory(pData, nSize);
    EncodedInputStream tInput(tMemory);
    tDocument.ParseStream(tInput);
    if (tDocument.HasParseError())
    {
        GetDocument_14075B390().sub_00000001407568C0();
        return false;
    }
    return true;
}
// Reads the named file of an archive into the document; clears the document when the file is missing, empty or has an error.
// 0x000000014075B390
bool sub_000000014075B390(Reader_14075B390* pThis, Owner_140758E30* pArchive)
{
    Entry_140758E30* const pEntry = sub_0000000140758E30(pArchive, *pThis->ppName, false);
    Lock_14075B390 tLock(&g_0000000141D3AED0);
    if (!pEntry || !pEntry->nSize)
    {
        GetDocument_14075B390().sub_00000001407568C0();
        return false;
    }
    return Load_14075B390(pEntry->pData, pEntry->nSize);
}

