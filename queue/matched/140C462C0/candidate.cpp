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

struct Record_140C0B2C0;
struct Optional_140C516A0
{
    char tValue[0xDA8];                     // 0x000
    bool bHasValue;                         // 0xDA8

    __forceinline Optional_140C516A0() : bHasValue(false) {}
    Optional_140C516A0(const Optional_140C516A0&);
    Optional_140C516A0& operator=(const Record_140C0B2C0& tFrom);   // 0x0000000140C50C50
};

struct UnknownFields_140C462C0
{
    void* pFields;                          // 0x00

    UnknownFields_140C462C0() : pFields(nullptr) {}
    ~UnknownFields_140C462C0();   // 0x0000000140A7CCF0
};
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// A generated protobuf message: three numbers.
struct Message_140C462C0
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140C462C0 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18
    unsigned int& nId() { return aFields[0]; }
    unsigned int& nKind() { return aFields[1]; }
    unsigned int& nLimit() { return aFields[2]; }

    __forceinline Message_140C462C0() : pVtbl(g_00000001417CBF80) { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_140C462C0() { pVtbl = g_00000001417CBF80; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; nId() = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; nKind() = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; nLimit() = n; }
};

struct Array_140C51170;
struct Store_140C462C0;
extern void* g_000000014178FD48[];   // 0x000000014178FD48
void sub_0000000140C4A160();   // 0x0000000140C4A160

struct Bound_140C462C0
{
    char aPlaceholders[8];                  // 0x00
    Store_140C462C0* pStore;                // 0x08
    Bound_140C462C0() {}
    Bound_140C462C0(Store_140C462C0* p) : pStore(p) {}
};
struct Bind_140C462C0
{
    void (*pfnCompare)();                   // 0x00
    Bound_140C462C0 tBound;                 // 0x08
    __forceinline Bind_140C462C0(const Bind_140C462C0& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140C462C0(void (*pfn)(), Store_140C462C0* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140C462C0
{
    const void* pVtbl;                      // 0x00
    Bind_140C462C0 tBind;                   // 0x08
    __forceinline Callable_140C462C0(const Bind_140C462C0& t) : tBind(t) { pVtbl = g_000000014178FD48; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140C51170
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140C51170(const Bind_140C462C0& t) { new ((void*)this) Callable_140C462C0(t); }
    ~Comparator_140C51170();
    Comparator_140C51170(const Comparator_140C51170&);
};
bool sub_0000000140C51170(Array_140C51170* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140C51170 compare);   // 0x0000000140C51170

struct Entry_140C462C0
{
    char unk0x00[0x70];
    unsigned long long nRecord;             // 0x70
    bool bHasRecord;                        // 0x78
    char unk0x79[0x1F];
};
struct Slot_140C462C0
{
    unsigned long long aValue[0xDA8 / 8];   // 0x000
    bool bHasValue;                         // 0xDA8
};
struct Request_140C462C0
{
    char unk0x00[0x18];
    unsigned int nId;                       // 0x18
};

struct Store_140C462C0
{
    char unk0x000[0x1E188];
    Entry_140C462C0* pEntries;              // 0x01E188
    char unk0x1E190[0xD3B18 - 0x1E190];
    Slot_140C462C0* pRecords;               // 0x0D3B18
    char unk0xD3B20[0x503940 - 0xD3B20];
    char tByKey[0x10];                      // 0x503940

    __forceinline bool Find(Guard_140C44300* pGuard, unsigned int nId, unsigned long long& nRecord)
    {
        D2_ASSERT(pGuard->mode != 2);
        Message_140C462C0 tKey;
        tKey.set_id(nId);
        tKey.set_limit(100);
        tKey.set_kind(0x4F5349);
        unsigned long long nWhere;
        void* pFound;
        if (sub_0000000140C51170((Array_140C51170*)tByKey, &tKey, nWhere, pFound, Bind_140C462C0(&sub_0000000140C4A160, this)))
        {
            if (pEntries[(unsigned long long)pFound].bHasRecord)
            {
                nRecord = pEntries[(unsigned long long)pFound].nRecord;
                return true;
            }
        }
        return false;
    }

    Optional_140C516A0 sub_0000000140C462C0(const Request_140C462C0* pRequest, Guard_140C44300* pGuard);
};

// Looks the request's record up by its id, under the caller's lock, and returns a copy when there is one.
// 0x0000000140C462C0
Optional_140C516A0 Store_140C462C0::sub_0000000140C462C0(const Request_140C462C0* pRequest, Guard_140C44300* pGuard)
{
    Optional_140C516A0 tResult;
    sub_0000000140C44300(pGuard, (Lock_140C44300*)this);
    unsigned long long nRecord;
    if (Find(pGuard, pRequest->nId, nRecord))
    {
        const Slot_140C462C0& tSlot = pRecords[nRecord];
        if (tSlot.bHasValue)
            tResult = *(const Record_140C0B2C0*)tSlot.aValue;
    }
    return tResult;
}
