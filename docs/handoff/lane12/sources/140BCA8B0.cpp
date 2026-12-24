#include "D2Assert.h"
#include <string.h>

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

void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

struct UnknownFields_140BCA8B0
{
    void* pFields;                          // 0x00

    UnknownFields_140BCA8B0() : pFields(nullptr) {}
    ~UnknownFields_140BCA8B0();   // 0x0000000140A02FE0
};
extern void* g_00000001416DE220[];   // 0x00000001416DE220

// A generated protobuf message: three numbers.
struct Message_140BCA8B0
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140BCA8B0 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18
    unsigned int& nId() { return aFields[0]; }
    unsigned int& nKind() { return aFields[1]; }
    unsigned int& nLimit() { return aFields[2]; }

    __forceinline Message_140BCA8B0() : pVtbl(g_00000001416DE220) { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_140BCA8B0() { pVtbl = g_00000001416DE220; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; nId() = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; nKind() = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; nLimit() = n; }
};

struct Array_140BD5D30;
struct Store_140BCA8B0;
extern void* g_00000001416A27A8[];   // 0x00000001416A27A8
// The table for groups holds the same bytes, and the linker kept one of the two.
extern void* g_00000001416A27A8_Groups[];   // 0x00000001416A27A8
void sub_0000000140BCED30();   // 0x0000000140BCED30
void sub_0000000140BCE0E0();   // 0x0000000140BCE0E0

struct Bound_140BCA8B0
{
    char aPlaceholders[8];                  // 0x00
    Store_140BCA8B0* pStore;                // 0x08
    Bound_140BCA8B0() {}
    Bound_140BCA8B0(Store_140BCA8B0* p) : pStore(p) {}
};
struct Bind_140BCA8B0
{
    void (*pfnCompare)();                   // 0x00
    Bound_140BCA8B0 tBound;                 // 0x08
    __forceinline Bind_140BCA8B0(const Bind_140BCA8B0& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140BCA8B0(void (*pfn)(), Store_140BCA8B0* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140BCA8B0
{
    const void* pVtbl;                      // 0x00
    Bind_140BCA8B0 tBind;                   // 0x08
    __forceinline Callable_140BCA8B0(const Bind_140BCA8B0& t) : tBind(t) { pVtbl = g_00000001416A27A8; }
};
struct GroupBind_140BCA8B0 : Bind_140BCA8B0
{
    __forceinline GroupBind_140BCA8B0(const GroupBind_140BCA8B0& t) : Bind_140BCA8B0(t) {}
    __forceinline GroupBind_140BCA8B0(void (*pfn)(), Store_140BCA8B0* p) : Bind_140BCA8B0(pfn, p) {}
};
struct GroupCallable_140BCA8B0
{
    const void* pVtbl;                      // 0x00
    GroupBind_140BCA8B0 tBind;                   // 0x08
    __forceinline GroupCallable_140BCA8B0(const GroupBind_140BCA8B0& t) : tBind(t) { pVtbl = g_00000001416A27A8_Groups; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140BD5D30
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140BD5D30(const Bind_140BCA8B0& t) { new ((void*)this) Callable_140BCA8B0(t); }
    __forceinline Comparator_140BD5D30(const GroupBind_140BCA8B0& t) { new ((void*)this) GroupCallable_140BCA8B0(t); }
    ~Comparator_140BD5D30();
    Comparator_140BD5D30(const Comparator_140BD5D30&);
};
bool sub_0000000140BD5D30(Array_140BD5D30* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140BD5D30 compare);   // 0x0000000140BD5D30

struct Text_140BCA8B0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Entry_140BCA8B0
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
struct Slot_140BCA8B0
{
    char unk0x000[0x88];
    Text_140BCA8B0 tName;                         // 0x088
    char unk0x098[0x40];
    bool bHasName;                          // 0x0D8
    char unk0x0D9[0xDA8 - 0xD9];
    bool bHasValue;                         // 0xDA8
};
struct Group_140BCA8B0
{
    char unk0x000[0x10];
    Text_140BCA8B0 tName;                         // 0x010
    char unk0x020[0x40];
    bool bHasName;                          // 0x060
    char unk0x061[0x228 - 0x61];
};
struct Request_140BCA8B0
{
    char unk0x00[0x18];
    unsigned int nId;                       // 0x18
};

struct Store_140BCA8B0
{
    char unk0x000[0x18];
    Group_140BCA8B0* pGroups;                     // 0x000018
    char unk0x020[0x1E188 - 0x20];
    Entry_140BCA8B0* pEntries;                    // 0x01E188
    char unk0x1E190[0xD3B18 - 0x1E190];
    Slot_140BCA8B0* pRecords;                     // 0x0D3B18
    char unk0xD3B20[0x4F9EB0 - 0xD3B20];
    char tGroupsByKey[0x10];                // 0x4F9EB0
    char unk0x4F9EC0[0x503940 - 0x4F9EC0];
    char tByKey[0x10];                      // 0x503940

    __forceinline const Group_140BCA8B0& Group(unsigned long long n) const { return pGroups[n]; }
    __forceinline bool Find(Guard_140BC8ED0* pGuard, unsigned int nId, unsigned long long& nRecord, unsigned long long& nWhere, void*& pFound)
    {
        D2_ASSERT(pGuard->mode != 2);
        Message_140BCA8B0 tKey;
        tKey.set_id(nId);
        tKey.set_limit(100);
        tKey.set_kind(0x4F5349);
        if (sub_0000000140BD5D30((Array_140BD5D30*)tByKey, &tKey, nWhere, pFound, Bind_140BCA8B0(&sub_0000000140BCED30, this)))
        {
            if (pEntries[(unsigned long long)pFound].bHasRecord)
            {
                nRecord = pEntries[(unsigned long long)pFound].nRecord;
                return true;
            }
        }
        return false;
    }
    __forceinline bool FindEntry(Guard_140BC8ED0* pGuard, const Request_140BCA8B0* pRequest, unsigned long long& nWhere, void*& pFound)
    {
        D2_ASSERT(pGuard->mode != 2);
        if (sub_0000000140BD5D30((Array_140BD5D30*)tByKey, (void*)pRequest, nWhere, pFound, Bind_140BCA8B0(&sub_0000000140BCED30, this)))
        {
            return true;
        }
        return false;
    }
    __forceinline bool FindGroup(Guard_140BC8ED0* pGuard, const unsigned long long& nGroup, unsigned long long& nWhere, void*& pFound)
    {
        sub_0000000140BC8ED0(pGuard, (Lock_140BC8ED0*)this);
        if (sub_0000000140BD5D30((Array_140BD5D30*)tGroupsByKey, (void*)&nGroup, nWhere, pFound, GroupBind_140BCA8B0(&sub_0000000140BCE0E0, this)))
        {
            return true;
        }
        return false;
    }

    bool sub_0000000140BCA8B0(const Request_140BCA8B0* pRequest, Text_140BCA8B0* pName, Guard_140BC8ED0* pGuard);
};

// Looks up the name for a request, under the caller's lock: that of its own record where it has one, and otherwise
// that of its group.
// 0x0000000140BCA8B0
bool Store_140BCA8B0::sub_0000000140BCA8B0(const Request_140BCA8B0* pRequest, Text_140BCA8B0* pName, Guard_140BC8ED0* pGuard)
{
    sub_0000000140BC8ED0(pGuard, (Lock_140BC8ED0*)this);
    bool bFound = false;
    unsigned long long nRecord;
    unsigned long long nWhere;
    void* pFound;
    if (Find(pGuard, pRequest->nId, nRecord, nWhere, pFound))
    {
        const Slot_140BCA8B0& tSlot = pRecords[nRecord];
        if (tSlot.bHasValue && tSlot.bHasName)
        {
            bFound = true;
            sub_00000001400648B0(pName, tSlot.tName.pData, tSlot.tName.nSize);
        }
    }
    else
    {
        if (FindEntry(pGuard, pRequest, nWhere, pFound) && pEntries[(unsigned long long)pFound].bActive && pEntries[(unsigned long long)pFound].bHasGroup)
        {
            if (FindGroup(pGuard, pEntries[(unsigned long long)pFound].nGroup, nWhere, pFound) && Group((unsigned long long)pFound).bHasName)
            {
                sub_00000001400648B0(pName, Group((unsigned long long)pFound).tName.pData, Group((unsigned long long)pFound).tName.nSize);
                bFound = true;
            }
        }
    }
    return bFound;
}
