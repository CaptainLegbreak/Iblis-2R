// iblis: std:c++17
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
struct View_140111C30 { const char* pText; unsigned long long nLength; };
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30
union Storage_14057C900
{
    unsigned long long nTagged;             // heap pointer | 1, or the object itself
    unsigned char aBuffer[0x48];
};
Storage_14057C900* sub_000000014057C900(Storage_14057C900* pThis, const Storage_14057C900* pOther);   // 0x000000014057C900
// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140069D50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140069D50(const char* pText);   // 0x0000000140069D50
    String_140069D50(const String_140069D50& t)
    {
        sub_0000000140111C30((String_140035890*)this, (const View_140111C30*)&t);
    }
    ~String_140069D50()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_140544B70
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140544B70
{
    unsigned long long aWords[10];

    Function_140544B70()
    {
        aWords[0] = 1;
    }
    Function_140544B70(const Function_140544B70& t)
    {
        sub_000000014057C900((Storage_14057C900*)this, (const Storage_14057C900*)&t);
    }
    ~Function_140544B70()
    {
        Handler_140544B70* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140544B70*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140544B70*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Request_140544B70
{
    String_140069D50 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140544B70 tOnLoaded;           // 0xC0

    Request_140544B70(const char* t) : sPath(t), nPriority(100) {}
    Request_140544B70(const Request_140544B70& t) : sPath(t.sPath), nPriority(t.nPriority), tOnLoaded(t.tOnLoaded) {}
};

struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + *reinterpret_cast<const unsigned int*>(this); }

    __forceinline int GetInt() const { return nInt; }
    __forceinline bool IsString() const { return (nFlags >> 10) & 1; }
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
static __forceinline It FindAt(JsonObject* pObject, const char* szName, It& tOut) { return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName))); }
static __forceinline It MemberEnd(JsonObject* pObject) { return It(reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    __forceinline void Assign(const char* szText) { assign(szText, *szText ? strlen(szText) : 0); }
};
struct String_140088E90
{
    void* a00[7];                           // 0x00

    String_140088E90();   // 0x000000014008DB20
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    __forceinline String_140088E90& operator=(String_140088E90&& t) { MoveFrom(t); return *this; }
    __forceinline void Assign(const char* szText) { reinterpret_cast<String_140035890*>(this)->Assign(szText); }
    ~String_140088E90();   // 0x0000000140064A00
};
struct Names_14051D760
{
    String_140088E90 a00[3];                        // 0x00

    Names_14051D760() {}
    Names_14051D760(const Names_14051D760&) = default;
    __forceinline Names_14051D760& operator=(Names_14051D760&& t)
    {
        Move(t.a00, a00, 3);
        return *this;
    }
    __forceinline static void Move(String_140088E90* s, String_140088E90* p, long long n)
    {
        do
        {
            p->MoveFrom(*s);
            ++p;
            ++s;
        } while (--n);
     }
};
struct Item_14051D760
{
    unsigned int n00;                       // 0x00
    Names_14051D760 tNames;                         // 0x08
};
struct Vector_14051E800
{
    Item_14051D760* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    Item_14051D760* Place(const unsigned int& nKey);   // 0x000000014051D760
    __forceinline Names_14051D760& Insert(const unsigned int nKey, Names_14051D760&& tNames)
    {
        const unsigned int nPlace = nKey;
        Item_14051D760* const pItem = Place(nPlace);
        pItem->n00 = nKey;
        pItem->tNames = static_cast<Names_14051D760&&>(tNames);
        return pItem->tNames;
    }
};
unsigned int sub_00000001402C2400(const char* szText, unsigned int nHash);   // 0x00000001402C2400
static __forceinline unsigned int HashText(const char* s) { return *s ? sub_00000001402C2400(s + 1, (0x811C9DC5 ^ (unsigned char)*s) * 0x1000193) : 0x811C9DC5; }
static __forceinline const char* GetText(JsonObject* pObject, const char* szName)
{
    It t = Find(pObject, szName);
    return !(t == MemberEnd(pObject)) ? t->value.GetString() : nullptr;
}
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
struct Object_00000001407C68F0;
bool sub_00000001407C88C0(Object_00000001407C68F0* pJson, Request_140544B70 tRequest);   // 0x00000001407C88C0
// iblis: differs the same function, seen through the types this unit names
struct Loader_14051B3B0
{
    char* szPath;                           // 0x00
    JsonValue* pJson;                       // 0x08
};

// Reads the file that names each item's normal, uber and ultra version and files the names under the item's hash.
// 0x000000014051B3B0
void sub_000000014051B3B0(Loader_14051B3B0* pThis, const char* szFile, Vector_14051E800* pTable)
{
    sub_0000000140BC6E70(pThis->szPath, 0x9B, "data/hd/items", szFile);
    if (sub_00000001407C88C0(reinterpret_cast<Object_00000001407C68F0*>(pThis->pJson), Request_140544B70(pThis->szPath)))
    {
        const JsonValue& tRoot = *pThis->pJson;
        for (JsonValue *p = tRoot.Begin(), *pEnd = p + *reinterpret_cast<const unsigned int*>(&tRoot); p != pEnd; ++p)
        {
            JsonMember* const pMember = reinterpret_cast<JsonMember*>(reinterpret_cast<JsonObject*>(p)->nMembers & 0xFFFFFFFFFFFFull);
            JsonObject* const pValue = reinterpret_cast<JsonObject*>(&pMember->value);
            const char* const szName = pMember->name.GetString();
            const char* const szNormal = GetText(pValue, "normal");
            const char* const szUber = GetText(pValue, "uber");
            const char* const szUltra = GetText(pValue, "ultra");
            Names_14051D760& tNames = pTable->Insert(HashText(szName), Names_14051D760());
            tNames.a00[0].Assign(szNormal);
            tNames.a00[1].Assign(szUber);
            tNames.a00[2].Assign(szUltra);
        }
    }
}
