struct Lock_140C44300;
struct Guard_140C44300
{
    Lock_140C44300* reader;                 // 0x00
    bool ownsReader;                        // 0x08
    char gap09[7];
    Lock_140C44300* writer;                 // 0x10
    bool ownsWriter;                        // 0x18
    char gap19[7];
    unsigned kind;                          // 0x20
    unsigned mode;                          // 0x24
    bool dirty;                             // 0x28
};
bool sub_0000000140C44300(Guard_140C44300* p, Lock_140C44300* q);   // 0x0000000140C44300

struct Array_140C51170;
struct Store_140C46AC0;
extern void* g_000000014178FD48[];   // 0x000000014178FD48
extern void* g_000000014178FE68[];   // 0x000000014178FE68
void sub_0000000140C49510();   // 0x0000000140C49510

struct Bound_140C46AC0
{
    char aPlaceholders[8];                  // 0x00
    Store_140C46AC0* pStore;                // 0x08
    Bound_140C46AC0() {}
    Bound_140C46AC0(Store_140C46AC0* p) : pStore(p) {}
};
struct Bind_140C46AC0
{
    void (*pfnCompare)();                   // 0x00
    Bound_140C46AC0 tBound;                 // 0x08
    __forceinline Bind_140C46AC0(const Bind_140C46AC0& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140C46AC0(void (*pfn)(), Store_140C46AC0* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140C46AC0
{
    const void* pVtbl;                      // 0x00
    Bind_140C46AC0 tBind;                   // 0x08
    __forceinline Callable_140C46AC0(const Bind_140C46AC0& t) : tBind(t) { pVtbl = g_000000014178FD48; }
};
// Compares by group: the callable captures the store alone.
struct ByGroup_140C46AC0
{
    Store_140C46AC0* pStore;                      // 0x00
};
struct GroupCallable_140C46AC0
{
    const void* pVtbl;                      // 0x00
    ByGroup_140C46AC0 tCompare;                   // 0x08
    __forceinline GroupCallable_140C46AC0(const ByGroup_140C46AC0& t) : tCompare(t) { pVtbl = g_000000014178FE68; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140C51170
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140C51170(const Bind_140C46AC0& t) { new ((void*)this) Callable_140C46AC0(t); }
    __forceinline Comparator_140C51170(const ByGroup_140C46AC0& t) { new ((void*)this) GroupCallable_140C46AC0(t); }
    ~Comparator_140C51170();
    Comparator_140C51170(const Comparator_140C51170&);
};
bool sub_0000000140C51170(Array_140C51170* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140C51170 compare);   // 0x0000000140C51170

template <typename T>
struct Optional_140C46AC0
{
    T tValue;                               // 0x00
    bool bHasValue;                         // 0x08

    Optional_140C46AC0(const Optional_140C46AC0& t) : bHasValue(t.bHasValue)
    {
        if (bHasValue)
            tValue = t.tValue;
    }
};
template <typename T>
inline bool operator<(const T& a, const Optional_140C46AC0<T>& b) { return b.bHasValue ? a < b.tValue : false; }
template <typename T>
inline bool operator!=(const T& a, const Optional_140C46AC0<T>& b) { return b.bHasValue ? a != b.tValue : true; }

struct Group_140C46AC0
{
    char unk0x000[0x218];
    bool bMember;                           // 0x218
    char unk0x219[0xF];
};
struct Entry_140C46AC0
{
    char unk0x00[0x48];
    Optional_140C46AC0<unsigned long long> tGroup;   // 0x48
    bool bMember;                           // 0x58
    char unk0x59[0x37];
    bool bActive;                           // 0x90
    char unk0x91[7];
};
struct Index_140C46AC0
{
    unsigned long long* pData;              // 0x00
    unsigned long long nSize;               // 0x08
};
struct Request_140C46AC0
{
    char unk0x00[0x18];
    unsigned int nId;                       // 0x18
};

struct Store_140C46AC0
{
    char unk0x000[0x18];
    Group_140C46AC0* pGroups;                     // 0x000018
    char unk0x020[0x1E188 - 0x20];
    Entry_140C46AC0* pEntries;                    // 0x01E188
    char unk0x1E190[0x4F9EB0 - 0x1E190];
    char tGroupsByKey[0x10];                // 0x4F9EB0
    char unk0x4F9EC0[0x4FF338 - 0x4F9EC0];
    Index_140C46AC0 tEntriesByGroup;              // 0x4FF338

    __forceinline int CompareGroup(const unsigned long long& nGroup, unsigned long long nEntry) const
    {
        if (!pEntries[nEntry].bActive || !pEntries[nEntry].tGroup.bHasValue)
            return 1;
        const Optional_140C46AC0<unsigned long long> tGroup = pEntries[nEntry].tGroup;
        if (nGroup < tGroup)
            return -1;
        if (nGroup != tGroup)
            return 1;
        return 0;
    }
    __forceinline bool FindGroup(Guard_140C44300* pGuard, const unsigned long long& nGroup, unsigned long long& nAt)
    {
        sub_0000000140C44300(pGuard, (Lock_140C44300*)this);
        unsigned long long nWhere;
        return sub_0000000140C51170((Array_140C51170*)tGroupsByKey, (void*)&nGroup, nWhere, (void*&)nAt, Bind_140C46AC0(&sub_0000000140C49510, this));
    }

    __forceinline bool FindEntries(const unsigned long long& nGroup, unsigned long long& nFirst, unsigned long long& nLast)
    {
        unsigned long long nWhere;
        void* pFound;
        if (!sub_0000000140C51170((Array_140C51170*)&tEntriesByGroup, (void*)&nGroup, nWhere, pFound, ByGroup_140C46AC0{ this }))
            return false;
        nFirst = nWhere;
        nLast = nFirst;
        while (nLast + 1 < tEntriesByGroup.nSize && CompareGroup(nGroup, tEntriesByGroup.pData[nLast + 1]) == 0)
            ++nLast;
        return true;
    }

    bool sub_0000000140C46AC0(const Request_140C46AC0* pRequest, Guard_140C44300* pGuard);
};

// Says whether a group, or one of the entries filed under it, is marked. The entries are sorted by group, so those of
// one group stand next to each other.
// 0x0000000140C46AC0
bool Store_140C46AC0::sub_0000000140C46AC0(const Request_140C46AC0* pRequest, Guard_140C44300* pGuard)
{
    bool bMember = false;
    sub_0000000140C44300(pGuard, (Lock_140C44300*)this);
    {
        unsigned long long nAt = 0;
        if (FindGroup(pGuard, pRequest->nId, nAt))
            bMember = pGroups[nAt].bMember;
    }
    unsigned long long nFirst;
    unsigned long long nLast;
    if (FindEntries(pRequest->nId, nFirst, nLast))
    {
        for (unsigned long long i = nFirst; i <= nLast; ++i)
            bMember |= pEntries[tEntriesByGroup.pData[i]].bMember;
    }
    return bMember;
}
