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
struct Values
{
    unsigned long long normal;              // 0x00
    unsigned long long nightmare;           // 0x08
    unsigned long long hell;                // 0x10
};
struct Modes6730
{
    Values expansion{ };                       // 0x00
    Values rotw{ };                            // 0x18
};
struct JsonLoad6730;
void sub_000000014027D4A0(JsonLoad6730* loader, JsonObject* object, Modes6730* modes);   // 0x000000014027D4A0
// A level of a desecrated zone.
struct ZoneLevel
{
    int nLevelId = 0;                       // 0x00
    int nWaypointLevelId = 0;               // 0x04
    Modes6730 tDifficulties{ } ;                // 0x08
};
struct ZoneLevels
{
    ZoneLevel* pData;                       // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = (nCapacity >> 1) + nCapacity;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            ZoneLevel* pNew = (ZoneLevel*)pAllocator->Allocate(nNew * sizeof(ZoneLevel), 0x10);
            ZoneLevel* pDest = pNew;
            for (ZoneLevel* p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
                new (pDest) ZoneLevel(*p);
            if (!bNotOwned)
            {
                ZoneLevel* pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline ZoneLevel& EmplaceBack()
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        ZoneLevel* pTo = pData + nSize;
        new (pTo) ZoneLevel();
        ++nSize;
        return *pTo;
    }
};
struct Zone
{
    int nId;                                // 0x00
    ZoneLevels tLevels;                     // 0x08
};
// What reads one level: the zone it goes to, what it has where the file says nothing, and the reader of the difficulties.
struct ReadZoneLevel
{
    Zone* pZone;                            // 0x00
    const Modes6730* pDefaults;             // 0x08
    JsonLoad6730* pLoader;                  // 0x10

    void Read(JsonObject& tObject) const;
};

// Adds a level of a desecrated zone: its id, that of its waypoint and its monster levels, the defaults where none are given.
// 0x000000014027D570
void ReadZoneLevel::Read(JsonObject& tObject) const
{
    ZoneLevel& tLevel = pZone->tLevels.EmplaceBack();
    tLevel.nLevelId = ReadInt(&tObject, "level_id");
    tLevel.nWaypointLevelId = ReadInt(&tObject, "waypoint_level_id");
    tLevel.tDifficulties = *pDefaults;
    if (JsonObject* pDifficulties = GetObject(&tObject, "difficulties"))
        sub_000000014027D4A0(pLoader, pDifficulties, &tLevel.tDifficulties);
}
