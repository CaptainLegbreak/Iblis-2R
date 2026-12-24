// iblis: std:c++17
#include <cstring>
struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + *reinterpret_cast<const unsigned int*>(this); }

    __forceinline int GetInt() const { return nInt; }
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
static __forceinline void ReadString(JsonObject* pObject, const char* szName, const char*& szValue)
{
    It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)))
        szValue = t->value.GetString();
}
struct String_14006BE20
{
    union
    {
        struct
        {
            unsigned int nLength;           // 0x00
            unsigned int nPad;              // 0x04
            unsigned long long nPointer;    // 0x08 (low 48 bits)
        };
        struct
        {
            char aInline[0x0D];             // 0x00
            signed char nInlineSpare;       // 0x0D
            unsigned short wFlags;          // 0x0E
        };
    };

    void SetPointer(const char* p) { nPointer = (nPointer & 0xFFFF000000000000ull) | (unsigned long long)p; }
    void SetLength(unsigned long long n) { nLength = (unsigned int)n; }
    unsigned short IsInline() const { return wFlags & 0x1000; }
    unsigned int GetLength() const { return IsInline() ? 13 - nInlineSpare : nLength; }
    const char* GetData() const { return IsInline() ? aInline : (const char*)(nPointer & 0xFFFFFFFFFFFFull); }
};

bool sub_000000014006BE20(const String_14006BE20* pLeft, const String_14006BE20* pRight);   // 0x000000014006BE20
// Finds a member of an object by a name whose length is known.
static __forceinline JsonMember* FindMemberByName(JsonObject* pObject, const char* szName, unsigned int nLength, JsonMember*& pLast)
{
    String_14006BE20 tName = {};
    tName.wFlags = 0x405;
    tName.nPointer = (tName.nPointer & 0xFFFF000000000000ull) | reinterpret_cast<unsigned long long>(szName);
    tName.nLength = nLength;
    JsonMember* p = reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull);
    // the image keeps the end in a register: the link knew that the comparison changes nothing
    JsonMember* const pEnd = p + pObject->nSize;
    for (; p != pEnd; ++p)
    {
        if (sub_000000014006BE20(&tName, reinterpret_cast<const String_14006BE20*>(&p->name)))
            break;
    }
    pLast = pEnd;
    return p;
}
struct Object_14006A120;
void sub_000000014006A120(Object_14006A120* pObject);   // 0x000000014006A120
void Clear(void* pObject);   // 0x0000000140069EC0
struct Pool_140069180;
Pool_140069180* sub_0000000140069180(Pool_140069180* pPool);   // 0x0000000140069180
struct Object_00000001407C68F0;
bool sub_00000001407C8A30(Object_00000001407C68F0* pObject, void* p2, void* p3, void* p4);   // 0x00000001407C8A30
// A JSON document.
struct JsonDocument
{
    JsonObject tRoot;                       // 0x00
    char unk0x10[0x10];
    char aAllocator[0x38];                  // 0x20

    __forceinline JsonDocument() { sub_0000000140069180(reinterpret_cast<Pool_140069180*>(this)); }
    __forceinline ~JsonDocument()
    {
        Clear(this);
        sub_000000014006A120(reinterpret_cast<Object_14006A120*>(aAllocator));
    }
};
struct String_140035890
{
    void* p00;                              // 0x00
    char aUnk08[0x20];

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
unsigned int sub_00000001402C2400(const char* szText, unsigned int nHash);   // 0x00000001402C2400
__forceinline unsigned int HashName(const char* szText)
{
    return *szText ? sub_00000001402C2400(szText + 1, (0x811C9DC5 ^ static_cast<unsigned char>(*szText)) * 0x1000193) : 0x811C9DC5;
}
struct Item_1408E7B20
{
    unsigned int n00;                       // 0x00
    String_140035890 tText;                 // 0x08
};
Item_1408E7B20* sub_00000001408E7B20(void* pThis, const unsigned int& nKey);   // 0x00000001408E7B20
struct FileSource
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
struct Loader_1408DDD20
{
    FileSource* pSource;                    // 0x00
};

// Loads which effect belongs to each kind of footprint.
template <typename T_> struct Hold_1408DDD20 { T_ p; };
// 0x00000001408DDD20
bool sub_00000001408DDD20(Hold_1408DDD20<Loader_1408DDD20*> p_pLoader)
{
    Loader_1408DDD20* pLoader = p_pLoader.p;
    JsonDocument tDocument;
    void* const p10 = pLoader->pSource->p10;
    void* const p08 = pLoader->pSource->p08;
    if (sub_00000001407C8A30(reinterpret_cast<Object_00000001407C68F0*>(&tDocument), p08, p10, const_cast<char*>("data/hd/global/FootprintDecals.json")))
    {
        JsonMember* pEnd;
        JsonMember* const p = FindMemberByName(&tDocument.tRoot, "parameters", 10, pEnd);
        if (p != pEnd)
        {
            const JsonValue& tParameters = p->value;
            for (JsonValue* pItem = tParameters.Begin(), *pItemEnd = tParameters.End(); pItem != pItemEnd; ++pItem)
            {
                const char* szEffect = "";
                const char* szFootprint = "";
                ReadString(reinterpret_cast<JsonObject*>(pItem), "footprintId", szFootprint);
                ReadString(reinterpret_cast<JsonObject*>(pItem), "vfxFile", szEffect);
                const unsigned int nFootprint = HashName(szFootprint);
                Item_1408E7B20* pEntry;
                {
                    const unsigned int nKey = nFootprint;
                    pEntry = sub_00000001408E7B20(nullptr, nKey);
                }
                pEntry->n00 = nFootprint;
                pEntry->tText.assign(szEffect, *szEffect ? strlen(szEffect) : 0);
            }
            return true;
        }
    }
    return false;
}
