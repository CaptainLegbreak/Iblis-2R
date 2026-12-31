// iblis: std:c++17
#include <cstring>
#include <new>
template<class T> __forceinline T Value(T v) { return v; }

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
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    __forceinline void Reserve(unsigned long long nCount)
    {
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: steers the order of the operands below
        if (nCount > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nCount)
                nNew = nCount;
            nCapacity = nNew;
            Entry_1404AFA40* pNew = (Entry_1404AFA40*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1404AFA40), 0x10);
            Entry_1404AFA40* pOut = pNew;
            Entry_1404AFA40* pEnd = pData + nSize;
            for (Entry_1404AFA40* p = pData; p != pEnd; ++p, ++pOut)
                *pOut = *p;
            if (!bFixed)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bFixed = 0;
        }
    }
    __forceinline Entry_1404AFA40& EmplaceBack()
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Entry_1404AFA40* pEntry = pData + nSize;
        *pEntry = Entry_1404AFA40();
        ++nSize;
        return *pEntry;
    }
};
// A string with a 0x30-byte buffer of its own; a negative capacity means the storage is not owned.
struct String_1404ABB60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;
    char aRoom[0x30];                       // 0x18

    __forceinline String_1404ABB60() { pData = aRoom; nSize = 0; *pData = 0; *reinterpret_cast<unsigned long long*>(&pData + 2) = 0x800000000000002F; }
    __forceinline ~String_1404ABB60()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
void sub_00000001404ABB60(const char* szText, String_1404ABB60* pOut);   // 0x00000001404ABB60
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
#pragma pack(push, 1)
struct MissileRecord_1404AC670
{
    unsigned short nId;                     // 0x000
    char szName[0x1CA];                     // 0x002
};
#pragma pack(pop)
struct DataTables_14009AA00
{
    char pad0000[0x1120];
    MissileRecord_1404AC670* pMissiles;             // 0x1120
    unsigned long long nMissiles;            // 0x1128
};
extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
static __forceinline const char* GetMissileName(int nMissile)
{
    DataTables_14009AA00* const pTables = g_0000000141D259F0;
    if ((unsigned long long)(long long)nMissile < pTables->nMissiles && nMissile >= 0)
        return pTables->pMissiles[nMissile].szName;
    return nullptr;
}
static __forceinline void Copy(char* pTo, const char* pFrom)
{
    unsigned long long n = strlen(pFrom);
    n = n < 0x2F ? n : 0x2F;
    memcpy(pTo, pFrom, n);
    pTo[n] = 0;
}
struct Path_1404AC670
{
    char sz[0x9B];                          // 0x00
};
struct Names_1404AC670
{
    char pad00[0x48];
    Vector_1404AFA40 tNames;                // 0x48

    void Load();
};

// Lists the missiles' names from the data tables, turns each into its key, then puts the names from the missiles
// file in their place.
// 0x00000001404AC670
void Names_1404AC670::Load()
{
    tNames.nSize = 0;
    for (int nTwice = 0; nTwice < 2; ++nTwice) {}   // non-original: the same
    long long nMissile = 0;
    while (const char* const szName = GetMissileName(nMissile))
    {
        Copy(tNames.EmplaceBack().szName, szName);
        nMissile = (int)tNames.nSize;
    }
    for (Entry_1404AFA40* p = tNames.pData, *pEnd = p + tNames.nSize; p != pEnd; ++p)
    {
        String_1404ABB60 sName;
        sub_00000001404ABB60(p->szName, &sName);
        Copy(p->szName, sName.pData);
    }
    Path_1404AC670 tPath = {};
    // non-original: the path passed on through copies, for the order of two operands in the vector's growth
    char* const& szPath = tPath.sz;
    const auto szPath1 = szPath;
    const auto& rsPath1 = szPath1;
    const auto& rsPath2 = rsPath1;
    const auto szPath2 = rsPath2;
    sub_0000000140B4CA00(szPath2, 0x9B, szPath2, "data/hd/missiles");
    sub_0000000140B4CA00(Value(szPath2), 0x9B, rsPath2, "missiles.json");
    Object_0000000140755B80 tJson;
    if (tJson.sub_0000000140757D50(Request_1404D62D0(szPath)) && reinterpret_cast<JsonValue*>(&tJson)->nFlags == 3)
    {
        JsonObject* pValue = reinterpret_cast<JsonObject*>(&tJson);
        JsonObject*& pObject = pValue;
        const auto& rpObject = pObject;   // non-original: the same
        for (Entry_1404AFA40* p = tNames.pData, *pEnd = p + tNames.nSize; p != pEnd; ++p)
        {
            alignas(16) Entry_1404AFA40 tName = *p;
            It it; FindMember(rpObject, &it.p, tName.szName);
            if (it != MemberEnd(rpObject) && it->value.IsString())
                Copy(Value(&tName)->szName, it->value.GetString());
            *p = tName;
        }
    }
}
