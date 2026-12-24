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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct View_1400F2880 { const char* pText; unsigned long long nLength; };
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880
union Storage_14050DEF0
{
    unsigned long long nTagged;             // heap pointer | 1, or the object itself
    unsigned char aBuffer[0x48];
};
Storage_14050DEF0* sub_000000014050DEF0(Storage_14050DEF0* pThis, const Storage_14050DEF0* pOther);   // 0x000000014050DEF0
// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    String_140064800(const String_140064800& t)
    {
        sub_00000001400F2880((String_1400357E0*)this, (const View_1400F2880*)&t);
    }
    ~String_140064800()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_1404D62D0
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_1404D62D0
{
    unsigned long long aWords[10];

    Function_1404D62D0()
    {
        aWords[0] = 1;
    }
    Function_1404D62D0(const Function_1404D62D0& t)
    {
        sub_000000014050DEF0((Storage_14050DEF0*)this, (const Storage_14050DEF0*)&t);
    }
    ~Function_1404D62D0()
    {
        Handler_1404D62D0* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_1404D62D0*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_1404D62D0*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Request_1404D62D0
{
    String_140064800 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1404D62D0 tOnLoaded;           // 0xC0

    Request_1404D62D0(const char* t) : sPath(t), nPriority(100) {}
    Request_1404D62D0(const Request_1404D62D0& t) : sPath(t.sPath), nPriority(t.nPriority), tOnLoaded(t.tOnLoaded) {}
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
static __forceinline It FindAt(JsonObject* pObject, const char* szName, It& tOut) { return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName))); }
static __forceinline It MemberEnd(JsonObject* pObject) { return It(reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline void Assign(const char* szText) { assign(szText, *szText ? strlen(szText) : 0); }
};
struct String_14007A040
{
    void* a00[7];                           // 0x00

    String_14007A040();   // 0x000000014007E430
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    __forceinline String_14007A040& operator=(String_14007A040&& t) { MoveFrom(t); return *this; }
    __forceinline void Assign(const char* szText) { reinterpret_cast<String_1400357E0*>(this)->Assign(szText); }
    ~String_14007A040();   // 0x000000014005FB00
};
struct Names_1404AF430
{
    String_14007A040 a00[3];                        // 0x00

    Names_1404AF430() {}
    Names_1404AF430(const Names_1404AF430&) = default;
    __forceinline Names_1404AF430& operator=(Names_1404AF430&& t)
    {
        Move(t.a00, a00, 3);
        return *this;
    }
    __forceinline static void Move(String_14007A040* s, String_14007A040* p, long long n)
    {
        do
        {
            p->MoveFrom(*s);
            ++p;
            ++s;
        } while (--n);
     }
};
struct Item_1404AF430
{
    unsigned int n00;                       // 0x00
    Names_1404AF430 tNames;                         // 0x08
};
struct Vector_1404B04D0
{
    Item_1404AF430* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    Item_1404AF430* Place(const unsigned int& nKey);   // 0x00000001404AF430
    __forceinline Names_1404AF430& Insert(const unsigned int nKey, Names_1404AF430&& tNames)
    {
        const unsigned int nPlace = nKey;
        Item_1404AF430* const pItem = Place(nPlace);
        pItem->n00 = nKey;
        pItem->tNames = static_cast<Names_1404AF430&&>(tNames);
        return pItem->tNames;
    }
};
unsigned int sub_0000000140279320(const char* szText, unsigned int nHash);   // 0x0000000140279320
static __forceinline unsigned int HashText(const char* s) { return *s ? sub_0000000140279320(s + 1, (0x811C9DC5 ^ (unsigned char)*s) * 0x1000193) : 0x811C9DC5; }
static __forceinline const char* GetText(JsonObject* pObject, const char* szName)
{
    It t = Find(pObject, szName);
    return !(t == MemberEnd(pObject)) ? t->value.GetString() : nullptr;
}
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
struct Object_0000000140755B80;
bool sub_0000000140757D50(Object_0000000140755B80* pJson, Request_1404D62D0 tRequest);   // 0x0000000140757D50
// iblis: differs the same function, seen through the types this unit names
struct Loader_1404AD020
{
    char* szPath;                           // 0x00
    JsonValue* pJson;                       // 0x08
};

// Reads the file that names each item's normal, uber and ultra version and files the names under the item's hash.
// 0x00000001404AD020
void sub_00000001404AD020(Loader_1404AD020* pThis, const char* szFile, Vector_1404B04D0* pTable)
{
    sub_0000000140B4CA00(pThis->szPath, 0x9B, "data/hd/items", szFile);
    if (sub_0000000140757D50(reinterpret_cast<Object_0000000140755B80*>(pThis->pJson), Request_1404D62D0(pThis->szPath)))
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
            Names_1404AF430& tNames = pTable->Insert(HashText(szName), Names_1404AF430());
            tNames.a00[0].Assign(szNormal);
            tNames.a00[1].Assign(szUber);
            tNames.a00[2].Assign(szUltra);
        }
    }
}
