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

struct UnknownFields_140BCAB60
{
    void* pFields;                          // 0x00

    UnknownFields_140BCAB60() : pFields(nullptr) {}
    ~UnknownFields_140BCAB60();   // 0x0000000140A02FE0
};
extern void* g_00000001416DE220[];   // 0x00000001416DE220

// A generated protobuf message: three numbers.
struct Message_140BCAB60
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140BCAB60 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18
    unsigned int& nId() { return aFields[0]; }
    unsigned int& nKind() { return aFields[1]; }
    unsigned int& nLimit() { return aFields[2]; }

    __forceinline Message_140BCAB60() : pVtbl(g_00000001416DE220) { nCachedSize = 0; aFields[0] = 0; aFields[1] = 0; aFields[2] = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_140BCAB60() { pVtbl = g_00000001416DE220; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; nId() = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; nKind() = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; nLimit() = n; }
};

struct Array_140BD5D30;
struct Store_140BCAB60;
extern void* g_00000001416A27A8[];   // 0x00000001416A27A8
// The table for groups holds the same bytes, and the linker kept one of the two.
extern void* g_00000001416A27A8_Groups[];   // 0x00000001416A27A8
void sub_0000000140BCED30();   // 0x0000000140BCED30
void sub_0000000140BCE0E0();   // 0x0000000140BCE0E0

struct Bound_140BCAB60
{
    char aPlaceholders[8];                  // 0x00
    Store_140BCAB60* pStore;                // 0x08
    Bound_140BCAB60() {}
    Bound_140BCAB60(Store_140BCAB60* p) : pStore(p) {}
};
struct Bind_140BCAB60
{
    void (*pfnCompare)();                   // 0x00
    Bound_140BCAB60 tBound;                 // 0x08
    __forceinline Bind_140BCAB60(const Bind_140BCAB60& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140BCAB60(void (*pfn)(), Store_140BCAB60* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140BCAB60
{
    const void* pVtbl;                      // 0x00
    Bind_140BCAB60 tBind;                   // 0x08
    __forceinline Callable_140BCAB60(const Bind_140BCAB60& t) : tBind(t) { pVtbl = g_00000001416A27A8; }
};
struct GroupBind_140BCAB60 : Bind_140BCAB60
{
    __forceinline GroupBind_140BCAB60(const GroupBind_140BCAB60& t) : Bind_140BCAB60(t) {}
    __forceinline GroupBind_140BCAB60(void (*pfn)(), Store_140BCAB60* p) : Bind_140BCAB60(pfn, p) {}
};
struct GroupCallable_140BCAB60
{
    const void* pVtbl;                      // 0x00
    GroupBind_140BCAB60 tBind;                   // 0x08
    __forceinline GroupCallable_140BCAB60(const GroupBind_140BCAB60& t) : tBind(t) { pVtbl = g_00000001416A27A8_Groups; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140BD5D30
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140BD5D30(const Bind_140BCAB60& t) { new ((void*)this) Callable_140BCAB60(t); }
    __forceinline Comparator_140BD5D30(const GroupBind_140BCAB60& t) { new ((void*)this) GroupCallable_140BCAB60(t); }
    ~Comparator_140BD5D30();
    Comparator_140BD5D30(const Comparator_140BD5D30&);
};
bool sub_0000000140BD5D30(Array_140BD5D30* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140BD5D30 compare);   // 0x0000000140BD5D30

struct Record_140B905F0
{
    ~Record_140B905F0();   // 0x0000000140B905F0
};

struct Text_140BCAB60
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Slot_140BCAB60
{
    char unk0x000[0x88];
    Text_140BCAB60 tName;                   // 0x088
    char unk0x098[0x40];
    bool bHasName;                          // 0x0D8
    char unk0x0D9[0xDA8 - 0xD9];
};

struct Optional_140BD6260
{
    char tValue[0xDA8];                     // 0x000
    bool bHasValue;                         // 0xDA8

    __forceinline ~Optional_140BD6260()
    {
        if (bHasValue)
            ((Record_140B905F0*)&tValue)->~Record_140B905F0();
    }
};

struct Group_140BCAB60
{
    char unk0x000[0x10];
    Text_140BCAB60 tName;                   // 0x010
    char unk0x020[0x40];
    bool bHasName;                          // 0x060
    char unk0x061[0x228 - 0x61];
};

struct Request_140BCAB60
{
    char unk0x00[0x18];
    unsigned int nId;                       // 0x18
};

struct Store_140BCAB60
{
    char unk0x000[0x18];
    Group_140BCAB60* pGroups;               // 0x000018
    char unk0x020[0x4F9EB0 - 0x20];
    char tGroupsByKey[0x10];                // 0x4F9EB0

    __forceinline const Group_140BCAB60& Group(unsigned long long n) const { return pGroups[n]; }
    __forceinline bool FindGroup(Guard_140BC8ED0* pGuard, const unsigned long long& nGroup, unsigned long long& nWhere, void*& pFound)
    {
        sub_0000000140BC8ED0(pGuard, (Lock_140BC8ED0*)this);
        if (sub_0000000140BD5D30((Array_140BD5D30*)tGroupsByKey, (void*)&nGroup, nWhere, pFound, GroupBind_140BCAB60(&sub_0000000140BCE0E0, this)))
        {
            return true;
        }
        return false;
    }

    bool sub_0000000140BCB270(const Request_140BCAB60* pRequest, Message_140BCAB60* pKey, Guard_140BC8ED0* pGuard);   // 0x0000000140BCB270
    Optional_140BD6260 sub_0000000140BCAE90(const Message_140BCAB60* pKey, Guard_140BC8ED0* pGuard);   // 0x0000000140BCAE90
    bool sub_0000000140BCAB60(const Request_140BCAB60* pRequest, Text_140BCAB60* pName, Guard_140BC8ED0* pGuard);
};

// Gives the name for a request, under the caller's lock: that of the group it names where there is one, and
// otherwise that of the record the request maps to.
// 0x0000000140BCAB60
bool Store_140BCAB60::sub_0000000140BCAB60(const Request_140BCAB60* pRequest, Text_140BCAB60* pName, Guard_140BC8ED0* pGuard)
{
    sub_0000000140BC8ED0(pGuard, (Lock_140BC8ED0*)this);
    Message_140BCAB60 tKey;
    bool bFound = false;
    unsigned long long nWhere;
    void* pFound;
    if (FindGroup(pGuard, pRequest->nId, nWhere, pFound))
    {
        if (Group((unsigned long long)pFound).bHasName)
        {
            sub_00000001400648B0(pName, Group((unsigned long long)pFound).tName.pData, Group((unsigned long long)pFound).tName.nSize);
            bFound = true;
        }
    }
    else if (sub_0000000140BCB270(pRequest, &tKey, pGuard))
    {
        Optional_140BD6260 tRecord = sub_0000000140BCAE90(&tKey, pGuard);
        if (tRecord.bHasValue)
        {
            const Slot_140BCAB60& tSlot = *(const Slot_140BCAB60*)tRecord.tValue;
            if (tSlot.bHasName)
            {
                sub_00000001400648B0(pName, tSlot.tName.pData, tSlot.tName.nSize);
                bFound = true;
            }
        }
    }
    return bFound;
}
