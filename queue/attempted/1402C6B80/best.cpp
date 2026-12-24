// iblis: std:c++17
#include <new>
// A JSON value: its size and capacity, and a 48-bit pointer to what it holds; the top 16 bits are its flags.
struct Value
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nPointer : 48;       // 0x08
    unsigned long long nFlags : 16;

    __forceinline bool IsInt() const { return (((const unsigned short*)this)[7] & 0x20) != 0; }
    __forceinline int GetInt() const { return *(const int*)this; }
    __forceinline const Value* Begin() const { return (const Value*)nPointer; }
    __forceinline const Value* End() const { return Begin() + nSize; }
};
struct Member
{
    Value tName;                            // 0x00
    Value tValue;                           // 0x10
};
struct MemberIterator
{
    Member* pMember;                        // 0x00

    MemberIterator(const MemberIterator& t) : pMember(t.pMember) {}
};
struct ObjectValue : Value
{
    __forceinline const Member* MemberEnd() const { return (const Member*)nPointer + nSize; }
    MemberIterator sub_0000000140069470(const char* pName);   // 0x0000000140069470
    // iblis: differs the same member function, seen through the types this unit names
};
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
bool sub_00000001402C6310(void* pContext, Object* pObject, const Value* pValue);   // 0x00000001402C6310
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

    void Read(ObjectValue& tGroup) const;
};
__forceinline bool Find(ObjectValue& tObject, const char* szName, const Member*& pFound)
{
    const MemberIterator& t = tObject.sub_0000000140069470(szName);
    const Member* const pEnd = tObject.MemberEnd();
    pFound = t.pMember;
    return pFound != pEnd;
}
__forceinline int GetIntOr0(ObjectValue& tObject, const char* szName)
{
    const Member* iter;
    if (!Find(tObject, szName, iter) || !iter->tValue.IsInt())
        return 0;
    return iter->tValue.GetInt();
}
__forceinline bool HasArray(ObjectValue& tObject, const char* szName)
{
    const Member* iter;
    return Find(tObject, szName, iter) && iter->tValue.nSize != 0;
}

// Reads one group of desecrated zones: its id, then every zone in it. A group without an id or zones is skipped.
// 0x00000001402C6B80
void ReadZoneGroup::Read(ObjectValue& tGroup) const
{
    const int groupId = GetIntOr0(tGroup, "group_id");
    if (groupId == 0)
    {
        sub_00000001402C2F30(pLog, "Invalid desecrated zone group id %d. Skipping.", groupId);
        return;
    }
    if (!HasArray(tGroup, "zones"))
    {
        sub_00000001402C2F30(pLog, "Empty or non-existant zone array for zone group %d. Skipping.", groupId);
        return;
    }
    Entry_1402C7A70& tEntry = pConfig->m_groups.EmplaceBack();
    tEntry.n00 = groupId;
    void* const pZoneContext = pContext;
    const Member* iter;
    if (Find(tGroup, "zones", iter))
    {
        const Value& tZones = iter->tValue;
        for (const Value* p = tZones.Begin(), *pEnd = tZones.End(); p != pEnd; ++p)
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
