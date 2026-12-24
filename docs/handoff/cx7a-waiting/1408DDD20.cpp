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
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140066420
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
struct String_140066B50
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

bool sub_0000000140066B50(const String_140066B50* pLeft, const String_140066B50* pRight);   // 0x0000000140066B50
// Finds a member of an object by a name whose length is known.
static __forceinline JsonMember* FindMemberByName(JsonObject* pObject, const char* szName, unsigned int nLength, JsonMember*& pLast)
{
    String_140066B50 tName = {};
    tName.wFlags = 0x405;
    tName.nPointer = (tName.nPointer & 0xFFFF000000000000ull) | reinterpret_cast<unsigned long long>(szName);
    tName.nLength = nLength;
    JsonMember* p = reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull);
    // the image keeps the end in a register: the link knew that the comparison changes nothing
    JsonMember* const pEnd = p + pObject->nSize;
    for (; p != pEnd; ++p)
    {
        if (sub_0000000140066B50(&tName, reinterpret_cast<const String_140066B50*>(&p->name)))
            break;
    }
    pLast = pEnd;
    return p;
}
struct Object_140064AF0;
void sub_0000000140064AF0(Object_140064AF0* pObject);   // 0x0000000140064AF0
void Clear(void* pObject);   // 0x0000000140064970
struct Pool_140063E90;
Pool_140063E90* sub_0000000140063E90(Pool_140063E90* pPool);   // 0x0000000140063E90
struct Object_0000000140755B80;
bool sub_0000000140758270(Object_0000000140755B80* pObject, void* p2, void* p3, void* p4);   // 0x0000000140758270
// A JSON document.
struct JsonDocument
{
    JsonObject tRoot;                       // 0x00
    char unk0x10[0x10];
    char aAllocator[0x38];                  // 0x20

    __forceinline JsonDocument() { sub_0000000140063E90(reinterpret_cast<Pool_140063E90*>(this)); }
    __forceinline ~JsonDocument()
    {
        Clear(this);
        sub_0000000140064AF0(reinterpret_cast<Object_140064AF0*>(aAllocator));
    }
};
struct String_1400357E0
{
    void* p00;                              // 0x00
    char aUnk08[0x20];

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
unsigned int sub_0000000140279320(const char* szText, unsigned int nHash);   // 0x0000000140279320
__forceinline unsigned int HashName(const char* szText)
{
    return *szText ? sub_0000000140279320(szText + 1, (0x811C9DC5 ^ static_cast<unsigned char>(*szText)) * 0x1000193) : 0x811C9DC5;
}
struct Item_1408766F0
{
    unsigned int n00;                       // 0x00
    String_1400357E0 tText;                 // 0x08
};
Item_1408766F0* sub_00000001408766F0(void* pThis, const unsigned int& nKey);   // 0x00000001408766F0
struct FileSource
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
struct Loader_14086C840
{
    FileSource* pSource;                    // 0x00
};

// Loads which effect belongs to each kind of footprint.
// 0x000000014086C840
bool sub_000000014086C840(Loader_14086C840* pLoader)
{
    JsonDocument tDocument;
    void* const p10 = pLoader->pSource->p10;
    void* const p08 = pLoader->pSource->p08;
    if (sub_0000000140758270(reinterpret_cast<Object_0000000140755B80*>(&tDocument), p08, p10, const_cast<char*>("data/hd/global/FootprintDecals.json")))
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
                Item_1408766F0* pEntry;
                {
                    const unsigned int nKey = nFootprint;
                    pEntry = sub_00000001408766F0(nullptr, nKey);
                }
                pEntry->n00 = nFootprint;
                pEntry->tText.assign(szEffect, *szEffect ? strlen(szEffect) : 0);
            }
            return true;
        }
    }
    return false;
}
