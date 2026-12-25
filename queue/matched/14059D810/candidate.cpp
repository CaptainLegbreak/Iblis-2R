// iblis: std:c++17
struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + *reinterpret_cast<const unsigned int*>(this); }

    __forceinline int GetInt() const { return nInt; }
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
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140066420
// iblis: differs the member function with the address of its result written out
struct It
{
    JsonMember* p;

    It() {}
    It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(p == o.p); }
    JsonMember* operator->() const { return p; }
};
static __forceinline It Find(JsonObject* pObject, const char* szName)
{
    It tOut;
    return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName)));
}
static __forceinline It MemberEnd(JsonObject* pObject) { return It(reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }
static __forceinline int ReadInt(JsonObject* pObject, const char* szName)
{
    It t = Find(pObject, szName);
    if (t == MemberEnd(pObject))
        return 0;
    return t->value.IsInt() ? t->value.nInt : 0;
}
static __forceinline bool ReadBool(JsonObject* pObject, const char* szName)
{
    const It t = Find(pObject, szName);
    if (t != MemberEnd(pObject))
        return t->value.nFlags == 10;
    return false;
}
static __forceinline It FindAt(JsonObject* pObject, const char* szName, It& tOut) { return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName))); }
struct ValueRef
{
    JsonValue* pValue;                      // 0x00
};
struct Object_140064AF0;
void sub_0000000140064AF0(Object_140064AF0* pObject);   // 0x0000000140064AF0
void Clear(void* pObject);   // 0x0000000140064970
struct Pool_140063E90;
Pool_140063E90* sub_0000000140063E90(Pool_140063E90* pPool);   // 0x0000000140063E90
struct Object_0000000140755B80;
void* sub_0000000140758270(Object_0000000140755B80* pObject, void* pStream);   // 0x0000000140758270
// iblis: differs the document and the stream are under the types this unit names
// A JSON document.
struct JsonDocument
{
    JsonObject tRoot;                       // 0x00
    char unk0x10[0x10];
    char aAllocator[0x30];                  // 0x20
    int nParseError;                        // 0x50
    char unk0x54[0x4];

    __forceinline bool HasParseError() const { return nParseError != 0; }

    __forceinline JsonDocument() { sub_0000000140063E90(reinterpret_cast<Pool_140063E90*>(this)); }
    __forceinline ~JsonDocument()
    {
        Clear(this);
        sub_0000000140064AF0(reinterpret_cast<Object_140064AF0*>(aAllocator));
    }
};

// RapidJSON's stream over a block of memory.
struct MemoryStream
{
    const char* src_;                       // 0x00
    const char* begin_;                     // 0x08
    const char* end_;                       // 0x10
    unsigned long long size_;               // 0x18

    __forceinline MemoryStream(const char* const& src, unsigned long long size) : src_(src), begin_(src), end_(size + src), size_(size) {}
    __forceinline char Peek() const { return src_ == end_ ? '\0' : *src_; }
    __forceinline char Take() { return src_ == end_ ? '\0' : *src_++; }
};

// The memory stream with eight bytes behind it that nothing here reads.
struct MemoryFile
{
    MemoryStream tStream;                   // 0x00
    long long unk0x20;                      // 0x20

    __forceinline MemoryFile(const char* src, unsigned long long size) : tStream(src, size) {}
};

// RapidJSON's input stream for UTF-8: skips the byte order mark.
struct EncodedInputStream
{
    MemoryStream& is_;                      // 0x00

    __forceinline EncodedInputStream(MemoryStream& is) : is_(is)
    {
        if (static_cast<unsigned char>(is_.Peek()) == 0xEFu) is_.Take();
        if (static_cast<unsigned char>(is_.Peek()) == 0xBBu) is_.Take();
        if (static_cast<unsigned char>(is_.Peek()) == 0xBFu) is_.Take();
    }
};
struct Array_0000000140492A60
{
    void* pData;                            // 0x00
};
extern Array_0000000140492A60 g_0000000141D39BA0;   // 0x0000000141D39BA0
void sub_0000000140492A60(Array_0000000140492A60* pArray);   // 0x0000000140492A60
struct BackInserter_14059C390 { Array_0000000140492A60* pArray; };
BackInserter_14059C390* sub_000000014059C390(BackInserter_14059C390* pResult, const JsonValue* pFirst, const JsonValue* pLast, Array_0000000140492A60* pArray, int nUnused);   // 0x000000014059C390
// iblis: differs the entries, the array and the empty callable (written as 0) are under the types this unit names
void sub_000000014059C100(Array_0000000140492A60* pArray);   // 0x000000014059C100
struct MemoryStream;
struct FileSource
{
    __forceinline MemoryStream Open() const;

    void* p00;                              // 0x00
    void* p08;                              // 0x08
    unsigned long long nSize;               // 0x10
};
__forceinline MemoryStream FileSource::Open() const { return MemoryStream(static_cast<const char*>(p08), nSize); }
struct Loader_14059D810
{
    FileSource* pSource;                    // 0x00
};

double GetDouble(const JsonValue* pValue);   // 0x00000001400C4D20
// iblis: differs a plain function here
extern "C" float cosf(float x);

extern float g_00000001418A013C;   // 0x00000001418A013C
extern float g_00000001418A001C;   // 0x00000001418A001C
extern float g_000000014189FA84;   // 0x000000014189FA84
extern int g_000000014190179C;   // 0x000000014190179C
extern int g_0000000141907B2C;   // 0x0000000141907B2C
extern float g_0000000141904634;   // 0x0000000141904634
extern float g_0000000141906BE4;   // 0x0000000141906BE4
extern float g_0000000141907DF4;   // 0x0000000141907DF4
extern float g_00000001419039B4;   // 0x00000001419039B4
extern float g_0000000141907974;   // 0x0000000141907974
extern float g_00000001419034E4;   // 0x00000001419034E4
extern float g_00000001418FFF94;   // 0x00000001418FFF94
extern float g_0000000141D39BB8;   // 0x0000000141D39BB8
extern float g_0000000141D39B80;   // 0x0000000141D39B80
extern float g_0000000141D39B84;   // 0x0000000141D39B84
extern float g_0000000141D37DBC;   // 0x0000000141D37DBC

static __forceinline void ReadFloat(JsonObject* pObject, const char* szName, float& fResult)
{
    const It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)))
        fResult = static_cast<float>(GetDouble(&t.p->value));
}
static __forceinline void ReadNumber(JsonObject* pObject, const char* szName, int& nResult)
{
    const It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)))
        nResult = t.p->value.nInt;
}
template <class T> static __forceinline void Swap(T& a, T& b)
{
    const T t = a;
    a = b;
    b = t;
}

// Loads how characters look at things: heights, bones, and the distances, times and angles of points of interest, each pair put in order.
// 0x000000014059D810
void sub_000000014059D810(void* pUnused, Loader_14059D810* pLoader)
{
    JsonDocument tDocument;
    const FileSource* pSource = pLoader->pSource;
    {
        const char* const pData = static_cast<const char*>(pSource->p08);
        const char* const& pBytes = pData;   // non-original: read through a reference, for the order of the two loads
        MemoryFile tFile(pBytes, pSource->nSize);
        EncodedInputStream tStream(tFile.tStream);
        sub_0000000140758270(reinterpret_cast<Object_0000000140755B80*>(&tDocument), &tStream);
    }
    if (tDocument.HasParseError())
        return;
    JsonObject* const pRoot = &tDocument.tRoot;
    ReadFloat(pRoot, "defaultCharacterLookAtHeightFraction", g_00000001418A013C);
    ReadFloat(pRoot, "defaultObjectLookAtHeightFraction", g_00000001418A001C);
    ReadFloat(pRoot, "defaultAttackHeightFraction", g_000000014189FA84);
    sub_0000000140492A60(&g_0000000141D39BA0);
    {
        It tFound;
        It t = FindAt(pRoot, "defaultLookAtBones", tFound);
        if (!(t == MemberEnd(pRoot)))
        {
            const JsonValue& tBones = t->value;
            sub_000000014059C390(reinterpret_cast<BackInserter_14059C390*>(&tFound), tBones.Begin(), tBones.End(), &g_0000000141D39BA0, 0);
        }
        else
        {
            sub_000000014059C100(&g_0000000141D39BA0);
        }
    }
    ReadNumber(pRoot, "poiAcquireDistance", g_000000014190179C);
    ReadNumber(pRoot, "poiMaxDistance", g_0000000141907B2C);
    ReadFloat(pRoot, "poiCloseDistance", g_0000000141904634);
    if (g_0000000141904634 > static_cast<float>(g_000000014190179C))
    {
        const float fClose = g_0000000141904634;
        g_0000000141904634 = static_cast<float>(g_000000014190179C);
        g_000000014190179C = static_cast<int>(fClose);
        if (g_0000000141904634 > static_cast<float>(g_0000000141907B2C))
        {
            const float fNext = g_0000000141904634;
            g_0000000141904634 = static_cast<float>(g_0000000141907B2C);
            g_0000000141907B2C = static_cast<int>(fNext);
        }
    }
    if (g_000000014190179C > g_0000000141907B2C)
        Swap(g_000000014190179C, g_0000000141907B2C);
    ReadFloat(pRoot, "poiGlanceMinTime", g_0000000141906BE4);
    ReadFloat(pRoot, "poiGlanceMaxTime", g_0000000141907DF4);
    if (g_0000000141906BE4 > g_0000000141907DF4)
        Swap(g_0000000141906BE4, g_0000000141907DF4);
    ReadFloat(pRoot, "poiCooldownMinTime", g_00000001419039B4);
    ReadFloat(pRoot, "poiCooldownMaxTime", g_0000000141907974);
    if (g_00000001419039B4 > g_0000000141907974)
        Swap(g_00000001419039B4, g_0000000141907974);
    ReadFloat(pRoot, "poiAcquireAngle", g_00000001419034E4);
    ReadFloat(pRoot, "poiMaxAngle", g_00000001418FFF94);
    if (g_00000001419034E4 > g_00000001418FFF94)
        Swap(g_00000001419034E4, g_00000001418FFF94);
    const float fAcquire = g_00000001419034E4 * 3.14159274f / 180.0f;
    const float fMax = g_00000001418FFF94 * 3.14159274f / 180.0f;
    g_0000000141D39BB8 = fAcquire;
    g_0000000141D39B80 = fMax;
    g_0000000141D39B84 = cosf(fAcquire);
    g_0000000141D37DBC = cosf(fMax);
}

