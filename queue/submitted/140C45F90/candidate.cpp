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

struct UnknownFields_140C45F90
{
    void* pFields;                          // 0x00

    UnknownFields_140C45F90() : pFields(nullptr) {}
    ~UnknownFields_140C45F90();   // 0x0000000140A7CCF0
};
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// A generated protobuf message: three numbers.
struct Message_140C45F90
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140C45F90 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18
    unsigned int& nId() { return aFields[0]; }
    unsigned int& nKind() { return aFields[1]; }
    unsigned int& nLimit() { return aFields[2]; }

    __forceinline Message_140C45F90() : pVtbl(g_00000001417CBF80) { nCachedSize = 0; aFields[0] = 0; aFields[1] = 0; aFields[2] = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_140C45F90() { pVtbl = g_00000001417CBF80; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; nId() = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; nKind() = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; nLimit() = n; }
};

struct Array_140C51170;
struct Store_140C45F90;
extern void* g_000000014178FD48[];   // 0x000000014178FD48
// The table for groups holds the same bytes, and the linker kept one of the two.
extern void* g_000000014178FD48_Groups[];   // 0x000000014178FD48
void sub_0000000140C4A160();   // 0x0000000140C4A160
void sub_0000000140C49510();   // 0x0000000140C49510

struct Bound_140C45F90
{
    char aPlaceholders[8];                  // 0x00
    Store_140C45F90* pStore;                // 0x08
    Bound_140C45F90() {}
    Bound_140C45F90(Store_140C45F90* p) : pStore(p) {}
};
struct Bind_140C45F90
{
    void (*pfnCompare)();                   // 0x00
    Bound_140C45F90 tBound;                 // 0x08
    __forceinline Bind_140C45F90(const Bind_140C45F90& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140C45F90(void (*pfn)(), Store_140C45F90* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140C45F90
{
    const void* pVtbl;                      // 0x00
    Bind_140C45F90 tBind;                   // 0x08
    __forceinline Callable_140C45F90(const Bind_140C45F90& t) : tBind(t) { pVtbl = g_000000014178FD48; }
};
struct GroupBind_140C45F90 : Bind_140C45F90
{
    __forceinline GroupBind_140C45F90(const GroupBind_140C45F90& t) : Bind_140C45F90(t) {}
    __forceinline GroupBind_140C45F90(void (*pfn)(), Store_140C45F90* p) : Bind_140C45F90(pfn, p) {}
};
struct GroupCallable_140C45F90
{
    const void* pVtbl;                      // 0x00
    GroupBind_140C45F90 tBind;                   // 0x08
    __forceinline GroupCallable_140C45F90(const GroupBind_140C45F90& t) : tBind(t) { pVtbl = g_000000014178FD48_Groups; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140C51170
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140C51170(const Bind_140C45F90& t) { new ((void*)this) Callable_140C45F90(t); }
    __forceinline Comparator_140C51170(const GroupBind_140C45F90& t) { new ((void*)this) GroupCallable_140C45F90(t); }
    ~Comparator_140C51170();
    Comparator_140C51170(const Comparator_140C51170&);
};
bool sub_0000000140C51170(Array_140C51170* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140C51170 compare);   // 0x0000000140C51170

struct Record_140C0B2C0
{
    ~Record_140C0B2C0();   // 0x0000000140C0B2C0
};

struct Text_140C45F90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Slot_140C45F90
{
    char unk0x000[0x88];
    Text_140C45F90 tName;                   // 0x088
    char unk0x098[0x40];
    bool bHasName;                          // 0x0D8
    char unk0x0D9[0xDA8 - 0xD9];
};

struct Optional_140C516A0
{
    char tValue[0xDA8];                     // 0x000
    bool bHasValue;                         // 0xDA8

    __forceinline ~Optional_140C516A0()
    {
        if (bHasValue)
            ((Record_140C0B2C0*)&tValue)->~Record_140C0B2C0();
    }
};

struct Group_140C45F90
{
    char unk0x000[0x10];
    Text_140C45F90 tName;                   // 0x010
    char unk0x020[0x40];
    bool bHasName;                          // 0x060
    char unk0x061[0x228 - 0x61];
};

struct Request_140C45F90
{
    char unk0x00[0x18];
    unsigned int nId;                       // 0x18
};

struct Store_140C45F90
{
    char unk0x000[0x18];
    Group_140C45F90* pGroups;               // 0x000018
    char unk0x020[0x4F9EB0 - 0x20];
    char tGroupsByKey[0x10];                // 0x4F9EB0

    __forceinline const Group_140C45F90& Group(unsigned long long n) const { return pGroups[n]; }
    __forceinline bool FindGroup(Guard_140C44300* pGuard, const unsigned long long& nGroup, unsigned long long& nWhere, void*& pFound)
    {
        sub_0000000140C44300(pGuard, (Lock_140C44300*)this);
        if (sub_0000000140C51170((Array_140C51170*)tGroupsByKey, (void*)&nGroup, nWhere, pFound, GroupBind_140C45F90(&sub_0000000140C49510, this)))
        {
            return true;
        }
        return false;
    }

    bool sub_0000000140C466A0(const Request_140C45F90* pRequest, Message_140C45F90* pKey, Guard_140C44300* pGuard);   // 0x0000000140C466A0
    Optional_140C516A0 sub_0000000140C462C0(const Message_140C45F90* pKey, Guard_140C44300* pGuard);   // 0x0000000140C462C0
    bool sub_0000000140C45F90(const Request_140C45F90* pRequest, Text_140C45F90* pName, Guard_140C44300* pGuard);
};

// Gives the name for a request, under the caller's lock: that of the group it names where there is one, and
// otherwise that of the record the request maps to.
// 0x0000000140C45F90
bool Store_140C45F90::sub_0000000140C45F90(const Request_140C45F90* pRequest, Text_140C45F90* pName, Guard_140C44300* pGuard)
{
    sub_0000000140C44300(pGuard, (Lock_140C44300*)this);
    Message_140C45F90 tKey;
    bool bFound = false;
    unsigned long long nWhere;
    void* pFound;
    if (FindGroup(pGuard, pRequest->nId, nWhere, pFound))
    {
        if (Group((unsigned long long)pFound).bHasName)
        {
            sub_0000000140069E00(pName, Group((unsigned long long)pFound).tName.pData, Group((unsigned long long)pFound).tName.nSize);
            bFound = true;
        }
    }
    else if (sub_0000000140C466A0(pRequest, &tKey, pGuard))
    {
        Optional_140C516A0 tRecord = sub_0000000140C462C0(&tKey, pGuard);
        if (tRecord.bHasValue)
        {
            const Slot_140C45F90& tSlot = *(const Slot_140C45F90*)tRecord.tValue;
            if (tSlot.bHasName)
            {
                sub_0000000140069E00(pName, tSlot.tName.pData, tSlot.tName.nSize);
                bFound = true;
            }
        }
    }
    return bFound;
}
