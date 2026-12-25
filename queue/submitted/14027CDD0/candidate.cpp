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
static __forceinline bool ReadBool(JsonObject* pObject, const char* szName)
{
    It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)))
        return t->value.nFlags == 10;
    return false;
}
static __forceinline JsonObject* GetObject(JsonObject* pObject, const char* szName)
{
    It t = Find(pObject, szName);
    return !(t == MemberEnd(pObject)) ? reinterpret_cast<JsonObject*>(&t->value) : nullptr;
}
static __forceinline int ReadIntOf(JsonValue* pValue, const char* szName) { return ReadInt(reinterpret_cast<JsonObject*>(pValue), szName); }

// A unique modifier that a herald always can have, and how likely it is.
struct UniqueMod
{
    int nMod;                               // 0x00
    int nChance;                            // 0x04
};
struct UniqueModPool
{
    UniqueMod* pData;                       // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline UniqueMod& EmplaceBack();
};
struct Array_1400850D0;
void sub_00000001400850D0(Array_1400850D0* pThis, unsigned long long nRequired);   // 0x00000001400850D0
__forceinline UniqueMod& UniqueModPool::EmplaceBack()
{
    if (nSize == nCapacity)
        sub_00000001400850D0(reinterpret_cast<Array_1400850D0*>(this), nCapacity + 1);
    UniqueMod* const pNew = &pData[nSize];
    *(unsigned long long*)pNew = 0;
    ++nSize;
    return *pNew;
}
struct Difficulty
{
    bool bLadderEnabled;                    // 0x00
    bool bNonLadderEnabled;                 // 0x01
    int nMaxHeraldTokens;                   // 0x04
    int nMaxHeraldTiers;                    // 0x08
    UniqueModPool tAlwaysUniqueMods;        // 0x10
};
unsigned long long sub_000000014027C0E0(void* pLog, JsonValue* pDefaults, unsigned long long nLevel);   // 0x000000014027C0E0
struct ReadDifficulty
{
    void* pLog;                             // 0x00

    void Read(Difficulty* pDifficulty, JsonObject* pObject, const char* szName) const;
};

// Reads what the named difficulty has: where it is on, its heralds' tiers and modifiers, and the defaults of its zones.
// 0x000000014027CDD0
void ReadDifficulty::Read(Difficulty* pDifficulty, JsonObject* pObject, const char* szName) const
{
    JsonObject* const pConfig = GetObject(pObject, szName);
    pDifficulty->bLadderEnabled = ReadBool(pConfig, "ladder_enabled");
    pDifficulty->bNonLadderEnabled = ReadBool(pConfig, "non_ladder_enabled");
    pDifficulty->nMaxHeraldTokens = ReadInt(pConfig, "max_herald_tokens");
    pDifficulty->nMaxHeraldTiers = ReadInt(pConfig, "max_herald_tiers");
    {
        It tPool = Find(pConfig, "always_unique_mod_pool");
        if (!(tPool == MemberEnd(pConfig)))
        {
            const JsonValue& tMods = tPool.p->value;
            for (JsonValue* p = tMods.Begin(), *pEnd = tMods.End(); p != pEnd; ++p)
            {
                UniqueMod& tMod = pDifficulty->tAlwaysUniqueMods.EmplaceBack();
                tMod.nMod = ReadIntOf(p, "unique_mod");
                tMod.nChance = ReadIntOf(p, "chance");
            }
        }
    }
    It t = Find(pConfig, "defaults");
    void* const pHere = pLog;
    // non-original: an empty loop that leaves no code; it keeps the log's load in front of the test
    for (int nOnce = 1; nOnce; --nOnce) {}
    sub_000000014027C0E0(pHere, !(t == MemberEnd(pConfig)) ? &t->value : nullptr, ~0ull);
}
