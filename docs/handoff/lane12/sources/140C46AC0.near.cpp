struct Lock_140BC8ED0;
struct Guard_140BC8ED0
{
    Lock_140BC8ED0* reader;                 // 0x00
    bool ownsReader;                        // 0x08
    char gap09[7];
    Lock_140BC8ED0* writer;                 // 0x10
    bool ownsWriter;                        // 0x18
    char gap19[7];
    unsigned kind;                          // 0x20
    unsigned mode;                          // 0x24
    bool dirty;                             // 0x28
};
bool sub_0000000140BC8ED0(Guard_140BC8ED0* p, Lock_140BC8ED0* q);   // 0x0000000140BC8ED0

struct Array_140BD5D30;
struct Store_140BCB690;
extern void* g_00000001416A27A8[];   // 0x00000001416A27A8
extern void* g_00000001416A2958[];   // 0x00000001416A2958
void sub_0000000140BCE0E0();   // 0x0000000140BCE0E0

struct Bound_140BCB690
{
    char aPlaceholders[8];                  // 0x00
    Store_140BCB690* pStore;                // 0x08
    Bound_140BCB690() {}
    Bound_140BCB690(Store_140BCB690* p) : pStore(p) {}
};
struct Bind_140BCB690
{
    void (*pfnCompare)();                   // 0x00
    Bound_140BCB690 tBound;                 // 0x08
    __forceinline Bind_140BCB690(const Bind_140BCB690& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140BCB690(void (*pfn)(), Store_140BCB690* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140BCB690
{
    const void* pVtbl;                      // 0x00
    Bind_140BCB690 tBind;                   // 0x08
    __forceinline Callable_140BCB690(const Bind_140BCB690& t) : tBind(t) { pVtbl = g_00000001416A27A8; }
};
// Compares by group: the callable captures the store alone.
struct ByGroup_140BCB690
{
    Store_140BCB690* pStore;                      // 0x00
};
struct GroupCallable_140BCB690
{
    const void* pVtbl;                      // 0x00
    ByGroup_140BCB690 tCompare;                   // 0x08
    __forceinline GroupCallable_140BCB690(const ByGroup_140BCB690& t) : tCompare(t) { pVtbl = g_00000001416A2958; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140BD5D30
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140BD5D30(const Bind_140BCB690& t) { new ((void*)this) Callable_140BCB690(t); }
    __forceinline Comparator_140BD5D30(const ByGroup_140BCB690& t) { new ((void*)this) GroupCallable_140BCB690(t); }
    ~Comparator_140BD5D30();
    Comparator_140BD5D30(const Comparator_140BD5D30&);
};
bool sub_0000000140BD5D30(Array_140BD5D30* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140BD5D30 compare);   // 0x0000000140BD5D30

template <typename T>
struct Optional_140BCB690
{
    T tValue;                               // 0x00
    bool bHasValue;                         // 0x08

    Optional_140BCB690(const Optional_140BCB690& t) : bHasValue(t.bHasValue)
    {
        if (bHasValue)
            tValue = t.tValue;
    }
};
template <typename T>
inline bool operator<(const T& a, const Optional_140BCB690<T>& b) { return b.bHasValue ? a < b.tValue : false; }
template <typename T>
inline bool operator!=(const T& a, const Optional_140BCB690<T>& b) { return b.bHasValue ? a != b.tValue : true; }

struct Group_140BCB690
{
    char unk0x000[0x218];
    bool bMember;                           // 0x218
    char unk0x219[0xF];
};
struct Entry_140BCB690
{
    char unk0x00[0x48];
    Optional_140BCB690<unsigned long long> tGroup;   // 0x48
    bool bMember;                           // 0x58
    char unk0x59[0x37];
    bool bActive;                           // 0x90
    char unk0x91[7];
};
struct Index_140BCB690
{
    unsigned long long* pData;              // 0x00
    unsigned long long nSize;               // 0x08
};
struct Request_140BCB690
{
    char unk0x00[0x18];
    unsigned int nId;                       // 0x18
};

struct Store_140BCB690
{
    char unk0x000[0x18];
    Group_140BCB690* pGroups;                     // 0x000018
    char unk0x020[0x1E188 - 0x20];
    Entry_140BCB690* pEntries;                    // 0x01E188
    char unk0x1E190[0x4F9EB0 - 0x1E190];
    char tGroupsByKey[0x10];                // 0x4F9EB0
    char unk0x4F9EC0[0x4FF338 - 0x4F9EC0];
    Index_140BCB690 tEntriesByGroup;              // 0x4FF338

    __forceinline int CompareGroup(const unsigned long long& nGroup, unsigned long long nEntry) const
    {
        if (!pEntries[nEntry].bActive || !pEntries[nEntry].tGroup.bHasValue)
            return 1;
        const Optional_140BCB690<unsigned long long> tGroup = pEntries[nEntry].tGroup;
        if (nGroup < tGroup)
            return -1;
        if (nGroup != tGroup)
            return 1;
        return 0;
    }
    __forceinline bool FindGroup(Guard_140BC8ED0* pGuard, const unsigned long long& nGroup, unsigned long long& nAt)
    {
        sub_0000000140BC8ED0(pGuard, (Lock_140BC8ED0*)this);
        unsigned long long nWhere;
        return sub_0000000140BD5D30((Array_140BD5D30*)tGroupsByKey, (void*)&nGroup, nWhere, (void*&)nAt, Bind_140BCB690(&sub_0000000140BCE0E0, this));
    }

    __forceinline bool FindEntries(const unsigned long long& nGroup, unsigned long long& nFirst, unsigned long long& nLast)
    {
        unsigned long long nWhere;
        void* pFound;
        if (!sub_0000000140BD5D30((Array_140BD5D30*)&tEntriesByGroup, (void*)&nGroup, nWhere, pFound, ByGroup_140BCB690{ this }))
            return false;
        nFirst = nWhere;
        nLast = nFirst;
        while (nLast + 1 < tEntriesByGroup.nSize && CompareGroup(nGroup, tEntriesByGroup.pData[nLast + 1]) == 0)
            ++nLast;
        return true;
    }

    bool sub_0000000140BCB690(const Request_140BCB690* pRequest, Guard_140BC8ED0* pGuard);
};

// Says whether a group, or one of the entries filed under it, is marked. The entries are sorted by group, so those of
// one group stand next to each other.
// 0x0000000140BCB690
bool Store_140BCB690::sub_0000000140BCB690(const Request_140BCB690* pRequest, Guard_140BC8ED0* pGuard)
{
    bool bMember = false;
    sub_0000000140BC8ED0(pGuard, (Lock_140BC8ED0*)this);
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
