// iblis: std:c++17
#include <new>
struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + *reinterpret_cast<const unsigned int*>(this); }

    __forceinline int GetInt() const { return nInt; }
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
    if (!(t == MemberEnd(pObject)))
        return t->value.nInt;
    return 0;
}
static __forceinline JsonObject* GetObject(JsonObject* pObject, const char* szName)
{
    It t = Find(pObject, szName);
    return !(t == MemberEnd(pObject)) ? reinterpret_cast<JsonObject*>(&t->value) : nullptr;
}
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
unsigned int sub_0000000140279320(const char* szText, unsigned int nHash);   // 0x0000000140279320
// The FNV-1a hash of a text, as the compile-time recursion.
static __forceinline unsigned int HashText(const char* szText, unsigned int nHash)
{
    return *szText ? sub_0000000140279320(szText + 1, (nHash ^ (unsigned char)*szText) * 0x1000193) : nHash;
}
void sub_0000000140279E40(void* pUnused, const char* szFormat, ...);   // 0x0000000140279E40
struct Object_140066420;
struct Text_140279A90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_140279A90(const Object_140066420* pObject, const char* szName);   // 0x0000000140279A90
    ~Text_140279A90()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Values
{
    const int* normal;              // 0x00
    const int* nightmare;           // 0x08
    const int* hell;                // 0x10
};
struct Modes6730
{
    Values expansion;                       // 0x00
    Values rotw;                            // 0x18
};
// non-original: the found member and the values stand in one object here, which gives the original's stack frame.
struct Defaults
{
    JsonMember* pMember;                    // 0x00
    Modes6730 tModes;                       // 0x08
};
struct Context
{
    void* game;                             // 0x00, the levels here; the verified tree has this name
    void* p08;                              // nothing here sets it
};
void sub_000000014027D390(Context* context, JsonObject* json, Values* values);   // 0x000000014027D390
struct JsonLoad6730
{
    Context* context;                       // 0x00
};
static __forceinline void ReadModes(JsonLoad6730* pLoader, JsonObject* pObject, Modes6730* pModes)
{
    if (JsonObject* p = GetObject(pObject, "expansion"))
        sub_000000014027D390(pLoader->context, p, &pModes->expansion);
    if (JsonObject* p = GetObject(pObject, "rotw"))
        sub_000000014027D390(pLoader->context, p, &pModes->rotw);
}
struct Zone
{
    unsigned int nId;                       // 0x00
};
// What reads one level: the zone it goes to, what it has where the file says nothing, and the reader of the difficulties.
struct ReadZoneLevel
{
    Zone* pZone;                            // 0x00
    const Modes6730* pDefaults;             // 0x08
    JsonLoad6730* pLoader;                  // 0x10
    void* p18;                              // 0x18, nothing here sets it

    void Read(JsonObject& tObject) const;   // 0x000000014027D570
};

struct Array_000000014009C390;
void sub_000000014009C760(Array_000000014009C390* pThis, unsigned long long nRequired);   // 0x000000014009C760
struct ZoneIds
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline unsigned int* begin() const { return pData; }
    __forceinline unsigned int* end() const { return pData + nSize; }
    __forceinline void PushBack(const unsigned int& nId)
    {
        const unsigned long long nIndex = &nId - pData;
        if (nSize == nCapacity)
            sub_000000014009C760(reinterpret_cast<Array_000000014009C390*>(this), nCapacity + 1);
        pData[nSize] = nIndex < nSize ? pData[nIndex] : nId;
        ++nSize;
    }
};
static __forceinline unsigned int* FindId(unsigned int* p, unsigned int* const pEnd, unsigned int nId)
{
    for (; p != pEnd; ++p)
        if (*p == nId)
            break;
    return p;
}
// What reads one zone: the log, the ids seen so far, and what a zone has where the file says nothing.
struct ReadZone
{
    void* pLog;                             // 0x00
    ZoneIds* pIds;                          // 0x08
    void* pLevels;                          // 0x10
    const Modes6730* pDefaults;             // 0x18

    bool Read(Zone* pZone, JsonObject* pObject) const;
};

// Reads a desecrated zone: its id, which has to be new, its monster levels and the levels that belong to it.
// 0x000000014027D0A0
bool ReadZone::Read(Zone* pZone, JsonObject* pObject) const
{
    Text_140279A90 tId(reinterpret_cast<const Object_140066420*>(pObject), "id");
    const char* const szId = tId.pData;
    pZone->nId = HashText(szId, 0x811C9DC5);
    if (pZone->nId == 0x811C9DC5)
    {
        sub_0000000140279E40(pLog, "Desecrated zone id is not valid.");
        return false;
    }
    if (FindId(pIds->begin(), pIds->end(), pZone->nId) != pIds->end())
    {
        sub_0000000140279E40(pLog, "Duplicate or collision found for desecrated zone id %s. Skipping.", szId);
        return false;
    }
    pIds->PushBack(pZone->nId);
    Context tContext;
    tContext.game = pLevels;
    JsonLoad6730 tLoader = { &tContext };
    Defaults tDefaults;
    tDefaults.tModes = *pDefaults;
    JsonMember* const pMember = *FindMember(pObject, &tDefaults.pMember, "difficulties");
    JsonObject* const pDifficulties = !(It(pMember) == MemberEnd(pObject)) ? reinterpret_cast<JsonObject*>(&pMember->value) : nullptr;
    if (pDifficulties)
        ReadModes(&tLoader, pDifficulties, &tDefaults.tModes);
    ReadZoneLevel tRead;
    tRead.pZone = pZone;
    tRead.pDefaults = &tDefaults.tModes;
    tRead.pLoader = &tLoader;
    It tLevels = Find(pObject, "levels");
    if (!(tLevels == MemberEnd(pObject)))
    {
        const JsonValue& t = tLevels.p->value;
        for (JsonValue* p = t.Begin(), *pEnd = t.End(); p != pEnd; ++p)
            tRead.Read(*reinterpret_cast<JsonObject*>(p));
    }
    return true;
}
