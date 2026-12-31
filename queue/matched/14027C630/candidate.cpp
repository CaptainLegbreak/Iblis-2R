// iblis: std:c++17
// reads one herald level from its JSON object

struct Element_14027E380
{
    int nMod;                               // 0x00
    int nBoost;                             // 0x04
    int nBehavior;                          // 0x08
};
struct Vector_14027E380
{
    Element_14027E380* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Element_14027E380& AddZeroed();   // 0x000000014027E380
};
struct MinionVector_14027C630
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct Entry_140078610
{
    int nHealthBoost;                       // 0x00
    int nDamageBoost;                       // 0x04
    int nTreasureClassBoost;                // 0x08
    int nMinionHealthBoost;                 // 0x0C
    int nMinionDamageBoost;                 // 0x10
    int nMinionTreasureClassBoost;          // 0x14
    int nMinionBehavior;                    // 0x18
    int nMinMinions;                        // 0x1C
    int nMaxMinions;                        // 0x20
    MinionVector_14027C630 tMinions;        // 0x28
    char a40[0x88 - 0x40];
    int nMinUniqueMods;                     // 0x88
    int nMaxUniqueMods;                     // 0x8C
    Vector_14027E380 tMods;              // 0x90
};
struct Vector_14027E4C0
{
    Entry_140078610* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Entry_140078610& EmplaceBack();   // 0x000000014027E4C0
};

struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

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
// iblis: differs the same objects under the type names this unit uses
struct It
{
    JsonMember* p;

    It() {}
    It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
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
    if (t != MemberEnd(pObject))
        return t->value.nInt;
    return 0;
}
static __forceinline bool ReadBool(JsonObject* pObject, const char* szName)
{
    const It t = Find(pObject, szName);
    if (t != MemberEnd(pObject))
        return t->value.nFlags == 10;
    return false;
}
static __forceinline const int& Clamp(const int& n, const int& nLow, const int& nHigh) { return n < nLow ? nLow : nHigh < n ? nHigh : n; }
static __forceinline JsonObject* ArrayBegin(const JsonValue* pArray) { return reinterpret_cast<JsonObject*>(((const JsonObject*)pArray)->nMembers & 0xFFFFFFFFFFFFull); }
static __forceinline JsonObject* ArrayEnd(const JsonValue* pArray) { return ArrayBegin(pArray) + ((const JsonObject*)pArray)->nSize; }
static __forceinline bool HasElements(JsonObject* pObject, const char* szName)
{
    It t = Find(pObject, szName);
    if (t != MemberEnd(pObject))
        return !(((const JsonObject*)&t->value)->nSize == 0);
    return false;
}
template <class F>
static __forceinline void ForEach(JsonObject* pObject, const char* szName, F tVisit)
{
    It t = Find(pObject, szName);
    if (t != MemberEnd(pObject))
    {
        const JsonValue& tArray = t->value;
        JsonObject* p = ArrayBegin(&tArray);
        JsonObject* const pEnd = ArrayEnd(&tArray);
        for (; p != pEnd; ++p)
        {
            JsonObject& tElement = *p;
            tVisit(&tElement);
        }

    }
}

struct Owner_14027CB10;
struct Reader_14027CB10
{
    Owner_14027CB10* pOwner;                // 0x00

    void Read(JsonObject* pObject);   // 0x000000014027CB10
};

struct Levels_14027C630
{
    char a00[0x60];                         // 0x00
    Vector_14027E4C0 tLevels;          // 0x60
};
struct ModReader_14027C630
{
    Entry_140078610* pLevel;                // 0x00

    __forceinline void operator()(JsonObject* pObject) const
    {
        Element_14027E380& t = pLevel->tMods.AddZeroed();
        t.nMod = ReadInt(pObject, "unique_mod");
        t.nBoost = ReadInt(pObject, "boost");
        t.nBehavior = Clamp(ReadInt(pObject, "behavior"), 0, 2);
    }
};
struct MinionReader_14027C630
{
    Entry_140078610* pLevel;                // 0x00

    __forceinline void operator()(JsonObject* pObject) { ((Reader_14027CB10*)this)->Read(pObject); }
};

struct Reader_14027C630
{
    Levels_14027C630* pOwner;               // 0x00

    void Read(JsonObject* pObject);
};

// 0x000000014027C630
void Reader_14027C630::Read(JsonObject* pObject)
{
    Entry_140078610& t = pOwner->tLevels.EmplaceBack();
    t.nHealthBoost = ReadInt(pObject, "herald_health_boost_percent");
    t.nDamageBoost = ReadInt(pObject, "herald_damage_boost_percent");
    t.nTreasureClassBoost = ReadInt(pObject, "herald_treasure_class_level_boost");
    t.nMinUniqueMods = ReadInt(pObject, "min_unique_mods");
    t.nMaxUniqueMods = ReadInt(pObject, "max_unique_mods");
    if (HasElements(pObject, "unique_mod_chance_boosts"))
        ForEach(pObject, "unique_mod_chance_boosts", ModReader_14027C630{&t});
    t.nMinionHealthBoost = ReadInt(pObject, "minion_health_boost_percent");
    t.nMinionDamageBoost = ReadInt(pObject, "minion_damage_boost_percent");
    t.nMinionTreasureClassBoost = ReadInt(pObject, "minion_treasure_class_level_boost");
    t.nMinionBehavior = Clamp(ReadInt(pObject, "minion_behavior"), 0, 2);
    t.nMinMinions = ReadInt(pObject, "min_minions");
    t.nMaxMinions = ReadInt(pObject, "max_minions");
    if (HasElements(pObject, "minions"))
        ForEach(pObject, "minions", MinionReader_14027C630{&t});
}
