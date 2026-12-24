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
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Record
{
    unsigned long long words[8];
};
struct Object
{
    unsigned int type;                      // 0x00
    Record* data;                           // 0x08
    unsigned long long size;                // 0x10
    unsigned long long capacity : 63;       // 0x18
    unsigned long long borrowed : 1;
    Record local[15];                       // 0x20

    __forceinline Object() : type(0x811C9DC5), data(local), size(0), capacity(15), borrowed(1) {}
    Object(const Object& source);   // 0x00000001402C6DE0
    __forceinline ~Object()
    {
        if (!borrowed)
        {
            Record* const p = data;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Vector_1402C4830
{
    Object* pData;                          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x00000001402C4830
    // iblis: differs its entries are the objects this unit names
};
struct Entry_1402C7A70
{
    int n00;                                // 0x00
    Vector_1402C4830 t08;                   // 0x08
};
struct Vector_1402C7A70
{
    Entry_1402C7A70& EmplaceBack();   // 0x00000001402C7A70
};
void sub_00000001402C2F30(void* pUnused, const char* szFormat, ...);   // 0x00000001402C2F30
struct Difficulty;
bool sub_00000001402C6310(void* pContext, Object* pObject, const JsonValue* pValue);   // 0x00000001402C6310
struct ZonesConfig
{
    char unk0x000[0x238];
    Vector_1402C7A70 m_groups;              // 0x238
};
// What reads one zone group: the log, the configuration it fills, and the context for the zones.
struct ReadZoneGroup
{
    void* pLog;                             // 0x00
    ZonesConfig* pConfig;                   // 0x08
    void* pContext;                         // 0x10

    void Read(JsonObject& tGroup) const;
};
__forceinline bool HasArray(JsonObject* pObject, const char* szName)
{
    It t = Find(pObject, szName);
    if (t == MemberEnd(pObject))
        return false;
    return t->value.nInt != 0;
}

// Reads one group of desecrated zones: its id, then every zone in it. A group without an id or zones is skipped.
// 0x00000001402C6B80
void ReadZoneGroup::Read(JsonObject& tGroup) const
{
    const int groupId = ReadInt(&tGroup, "group_id");
    if (groupId == 0)
    {
        sub_00000001402C2F30(pLog, "Invalid desecrated zone group id %d. Skipping.", groupId);
        return;
    }
    if (!HasArray(&tGroup, "zones"))
    {
        sub_00000001402C2F30(pLog, "Empty or non-existant zone array for zone group %d. Skipping.", groupId);
        return;
    }
    Entry_1402C7A70& tEntry = pConfig->m_groups.EmplaceBack();
    tEntry.n00 = groupId;
    void* const pZoneContext = pContext;
    const It iter = Find(&tGroup, "zones");
    if (iter != MemberEnd(&tGroup))
    {
        const JsonValue& tZones = iter->value;
        for (const JsonValue* p = tZones.Begin(), *pEnd = tZones.End(); p != pEnd; ++p)
        {
            Object tZone;
            if (sub_00000001402C6310(pZoneContext, &tZone, p))
            {
                Vector_1402C4830& tTo = tEntry.t08;
                if (tTo.nSize == tTo.nCapacity)
                    tTo.Reserve(tTo.nCapacity + 1);
                new (&tTo.pData[tTo.nSize]) Object(tZone);
                ++tTo.nSize;
            }
        }
    }
}
