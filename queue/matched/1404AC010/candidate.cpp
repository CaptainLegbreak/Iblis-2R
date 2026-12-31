// iblis: std:c++17
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0 { char* pData; unsigned long long nSize, nCapacity; char aBuffer[16]; };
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
    unsigned long long aWords[9];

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


struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x38];
};
struct Object_0000000140755B80
{
    Object_0000000140755B80();   // 0x0000000140063E90
    ~Object_0000000140755B80() { Clear(); }
    void Clear();   // 0x0000000140064970
    bool sub_0000000140757D50(Request_1404D62D0 tRequest);   // 0x0000000140757D50

    unsigned long long aValue[2];           // 0x00
    char aUnk0x10[0x10];                    // 0x10
    Member_0000000140064AF0 tMember;        // 0x20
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

struct Entry_1404AFA40
{
    char szName[0x30];                      // 0x00
};
struct Vector_1404AFA40
{
    Entry_1404AFA40* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;

    Entry_1404AFA40& EmplaceBack();         // 0x00000001404AFA40
};
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
#pragma pack(push, 1)
struct MonsterRecord_1404AC010
{
    unsigned short nId;                     // 0x000
    char szName[0x1FA];                     // 0x002
};
#pragma pack(pop)
struct DataTables_14009AA00
{
    char pad0000[0xF58];
    MonsterRecord_1404AC010* pMonsters;     // 0xF58
    unsigned long long nMonsters;           // 0xF60
};
extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
static __forceinline const char* GetMonsterName(short nMonster)
{
    DataTables_14009AA00* const pTables = g_0000000141D259F0;
    if ((unsigned long long)(long long)nMonster < pTables->nMonsters && nMonster >= 0)
        return pTables->pMonsters[nMonster].szName;
    return nullptr;
}
static __forceinline void Copy(char* pTo, const char* pFrom)
{
    unsigned long long n = strlen(pFrom);
    n = n < 0x2F ? n : 0x2F;
    memcpy(pTo, pFrom, n);
    pTo[n] = 0;
}
struct Path_1404AC010
{
    char sz[0x9B];                          // 0x00
};
struct Names_1404AC010
{
    char pad00[0x18];
    Vector_1404AFA40 tNames;                // 0x18

    void Load();
};

// Lists the monsters' names from the data tables, then puts the names from the monsters file in their place.
// 0x00000001404AC010
void Names_1404AC010::Load()
{
    tNames.nSize = 0;
    short nMonster = 0;
    while (const char* const szName = GetMonsterName(nMonster))
    {
        Copy(tNames.EmplaceBack().szName, szName);
        nMonster = (short)tNames.nSize;
    }
    Path_1404AC010 tPath = {};
    char* const szPath = tPath.sz;
    sub_0000000140B4CA00(szPath, 0x9B, szPath, "data/hd/character");
    sub_0000000140B4CA00(szPath, 0x9B, szPath, "monsters.json");
    Object_0000000140755B80 tJson;
    if (tJson.sub_0000000140757D50(Request_1404D62D0(szPath)))
    {
        JsonObject* const pObject = reinterpret_cast<JsonObject*>(&tJson);
        for (Entry_1404AFA40* p = tNames.pData, *pEnd = p + tNames.nSize; p != pEnd; ++p)
        {
            It it; FindMember(pObject, &it.p, p->szName);
            if (it != MemberEnd(pObject))
                Copy(p->szName, it->value.GetString());
        }
    }
}
