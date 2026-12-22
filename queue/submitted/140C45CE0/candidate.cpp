#include "D2Assert.h"
#include <string.h>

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

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

struct UnknownFields_140C45CE0
{
    void* pFields;                          // 0x00

    UnknownFields_140C45CE0() : pFields(nullptr) {}
    ~UnknownFields_140C45CE0();   // 0x0000000140A7CCF0
};
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// A generated protobuf message: three numbers.
struct Message_140C45CE0
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140C45CE0 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18
    unsigned int& nId() { return aFields[0]; }
    unsigned int& nKind() { return aFields[1]; }
    unsigned int& nLimit() { return aFields[2]; }

    __forceinline Message_140C45CE0() : pVtbl(g_00000001417CBF80) { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_140C45CE0() { pVtbl = g_00000001417CBF80; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; nId() = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; nKind() = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; nLimit() = n; }
};

struct Array_140C51170;
struct Store_140C45CE0;
extern void* g_000000014178FD48[];   // 0x000000014178FD48
// The table for groups holds the same bytes, and the linker kept one of the two.
extern void* g_000000014178FD48_Groups[];   // 0x000000014178FD48
void sub_0000000140C4A160();   // 0x0000000140C4A160
void sub_0000000140C49510();   // 0x0000000140C49510

struct Bound_140C45CE0
{
    char aPlaceholders[8];                  // 0x00
    Store_140C45CE0* pStore;                // 0x08
    Bound_140C45CE0() {}
    Bound_140C45CE0(Store_140C45CE0* p) : pStore(p) {}
};
struct Bind_140C45CE0
{
    void (*pfnCompare)();                   // 0x00
    Bound_140C45CE0 tBound;                 // 0x08
    __forceinline Bind_140C45CE0(const Bind_140C45CE0& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140C45CE0(void (*pfn)(), Store_140C45CE0* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140C45CE0
{
    const void* pVtbl;                      // 0x00
    Bind_140C45CE0 tBind;                   // 0x08
    __forceinline Callable_140C45CE0(const Bind_140C45CE0& t) : tBind(t) { pVtbl = g_000000014178FD48; }
};
struct GroupBind_140C45CE0 : Bind_140C45CE0
{
    __forceinline GroupBind_140C45CE0(const GroupBind_140C45CE0& t) : Bind_140C45CE0(t) {}
    __forceinline GroupBind_140C45CE0(void (*pfn)(), Store_140C45CE0* p) : Bind_140C45CE0(pfn, p) {}
};
struct GroupCallable_140C45CE0
{
    const void* pVtbl;                      // 0x00
    GroupBind_140C45CE0 tBind;                   // 0x08
    __forceinline GroupCallable_140C45CE0(const GroupBind_140C45CE0& t) : tBind(t) { pVtbl = g_000000014178FD48_Groups; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140C51170
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140C51170(const Bind_140C45CE0& t) { new ((void*)this) Callable_140C45CE0(t); }
    __forceinline Comparator_140C51170(const GroupBind_140C45CE0& t) { new ((void*)this) GroupCallable_140C45CE0(t); }
    ~Comparator_140C51170();
    Comparator_140C51170(const Comparator_140C51170&);
};
bool sub_0000000140C51170(Array_140C51170* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140C51170 compare);   // 0x0000000140C51170

struct Text_140C45CE0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Entry_140C45CE0
{
    char unk0x00[0x48];
    unsigned long long nGroup;              // 0x48
    bool bHasGroup;                         // 0x50
    char unk0x51[0x1F];
    unsigned long long nRecord;             // 0x70
    bool bHasRecord;                        // 0x78
    char unk0x79[0x17];
    bool bActive;                           // 0x90
    char unk0x91[7];
};
struct Slot_140C45CE0
{
    char unk0x000[0x88];
    Text_140C45CE0 tName;                         // 0x088
    char unk0x098[0x40];
    bool bHasName;                          // 0x0D8
    char unk0x0D9[0xDA8 - 0xD9];
    bool bHasValue;                         // 0xDA8
};
struct Group_140C45CE0
{
    char unk0x000[0x10];
    Text_140C45CE0 tName;                         // 0x010
    char unk0x020[0x40];
    bool bHasName;                          // 0x060
    char unk0x061[0x228 - 0x61];
};
struct Request_140C45CE0
{
    char unk0x00[0x18];
    unsigned int nId;                       // 0x18
};

struct Store_140C45CE0
{
    char unk0x000[0x18];
    Group_140C45CE0* pGroups;                     // 0x000018
    char unk0x020[0x1E188 - 0x20];
    Entry_140C45CE0* pEntries;                    // 0x01E188
    char unk0x1E190[0xD3B18 - 0x1E190];
    Slot_140C45CE0* pRecords;                     // 0x0D3B18
    char unk0xD3B20[0x4F9EB0 - 0xD3B20];
    char tGroupsByKey[0x10];                // 0x4F9EB0
    char unk0x4F9EC0[0x503940 - 0x4F9EC0];
    char tByKey[0x10];                      // 0x503940

    __forceinline const Group_140C45CE0& Group(unsigned long long n) const { return pGroups[n]; }
    __forceinline bool Find(Guard_140C44300* pGuard, unsigned int nId, unsigned long long& nRecord, unsigned long long& nWhere, void*& pFound)
    {
        D2_ASSERT(pGuard->mode != 2);
        Message_140C45CE0 tKey;
        tKey.set_id(nId);
        tKey.set_limit(100);
        tKey.set_kind(0x4F5349);
        if (sub_0000000140C51170((Array_140C51170*)tByKey, &tKey, nWhere, pFound, Bind_140C45CE0(&sub_0000000140C4A160, this)))
        {
            if (pEntries[(unsigned long long)pFound].bHasRecord)
            {
                nRecord = pEntries[(unsigned long long)pFound].nRecord;
                return true;
            }
        }
        return false;
    }
    __forceinline bool FindEntry(Guard_140C44300* pGuard, const Request_140C45CE0* pRequest, unsigned long long& nWhere, void*& pFound)
    {
        D2_ASSERT(pGuard->mode != 2);
        if (sub_0000000140C51170((Array_140C51170*)tByKey, (void*)pRequest, nWhere, pFound, Bind_140C45CE0(&sub_0000000140C4A160, this)))
        {
            return true;
        }
        return false;
    }
    __forceinline bool FindGroup(Guard_140C44300* pGuard, const unsigned long long& nGroup, unsigned long long& nWhere, void*& pFound)
    {
        sub_0000000140C44300(pGuard, (Lock_140C44300*)this);
        if (sub_0000000140C51170((Array_140C51170*)tGroupsByKey, (void*)&nGroup, nWhere, pFound, GroupBind_140C45CE0(&sub_0000000140C49510, this)))
        {
            return true;
        }
        return false;
    }

    bool sub_0000000140C45CE0(const Request_140C45CE0* pRequest, Text_140C45CE0* pName, Guard_140C44300* pGuard);
};

// Looks up the name for a request, under the caller's lock: that of its own record where it has one, and otherwise
// that of its group.
// 0x0000000140C45CE0
bool Store_140C45CE0::sub_0000000140C45CE0(const Request_140C45CE0* pRequest, Text_140C45CE0* pName, Guard_140C44300* pGuard)
{
    sub_0000000140C44300(pGuard, (Lock_140C44300*)this);
    bool bFound = false;
    unsigned long long nRecord;
    unsigned long long nWhere;
    void* pFound;
    if (Find(pGuard, pRequest->nId, nRecord, nWhere, pFound))
    {
        const Slot_140C45CE0& tSlot = pRecords[nRecord];
        if (tSlot.bHasValue && tSlot.bHasName)
        {
            bFound = true;
            sub_0000000140069E00(pName, tSlot.tName.pData, tSlot.tName.nSize);
        }
    }
    else
    {
        if (FindEntry(pGuard, pRequest, nWhere, pFound) && pEntries[(unsigned long long)pFound].bActive && pEntries[(unsigned long long)pFound].bHasGroup)
        {
            if (FindGroup(pGuard, pEntries[(unsigned long long)pFound].nGroup, nWhere, pFound) && Group((unsigned long long)pFound).bHasName)
            {
                sub_0000000140069E00(pName, Group((unsigned long long)pFound).tName.pData, Group((unsigned long long)pFound).tName.nSize);
                bFound = true;
            }
        }
    }
    return bFound;
}
