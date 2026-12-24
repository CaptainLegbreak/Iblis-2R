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

struct Record_140B905F0;
struct Optional_140BD6260
{
    char tValue[0xDA8];                     // 0x000
    bool bHasValue;                         // 0xDA8

    __forceinline Optional_140BD6260() : bHasValue(false) {}
    Optional_140BD6260(const Optional_140BD6260&);
    Optional_140BD6260& operator=(const Record_140B905F0& tFrom);   // 0x0000000140BD5810
};

struct UnknownFields_140BCAE90
{
    void* pFields;                          // 0x00

    UnknownFields_140BCAE90() : pFields(nullptr) {}
    ~UnknownFields_140BCAE90();   // 0x0000000140A02FE0
};
extern void* g_00000001416DE220[];   // 0x00000001416DE220

// A generated protobuf message: three numbers.
struct Message_140BCAE90
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140BCAE90 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18
    unsigned int& nId() { return aFields[0]; }
    unsigned int& nKind() { return aFields[1]; }
    unsigned int& nLimit() { return aFields[2]; }

    __forceinline Message_140BCAE90() : pVtbl(g_00000001416DE220) { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_140BCAE90() { pVtbl = g_00000001416DE220; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; nId() = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; nKind() = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; nLimit() = n; }
};

struct Array_140BD5D30;
struct Store_140BCAE90;
extern void* g_00000001416A27A8[];   // 0x00000001416A27A8
void sub_0000000140BCED30();   // 0x0000000140BCED30

struct Bound_140BCAE90
{
    char aPlaceholders[8];                  // 0x00
    Store_140BCAE90* pStore;                // 0x08
    Bound_140BCAE90() {}
    Bound_140BCAE90(Store_140BCAE90* p) : pStore(p) {}
};
struct Bind_140BCAE90
{
    void (*pfnCompare)();                   // 0x00
    Bound_140BCAE90 tBound;                 // 0x08
    __forceinline Bind_140BCAE90(const Bind_140BCAE90& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140BCAE90(void (*pfn)(), Store_140BCAE90* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140BCAE90
{
    const void* pVtbl;                      // 0x00
    Bind_140BCAE90 tBind;                   // 0x08
    __forceinline Callable_140BCAE90(const Bind_140BCAE90& t) : tBind(t) { pVtbl = g_00000001416A27A8; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140BD5D30
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140BD5D30(const Bind_140BCAE90& t) { new ((void*)this) Callable_140BCAE90(t); }
    ~Comparator_140BD5D30();
    Comparator_140BD5D30(const Comparator_140BD5D30&);
};
bool sub_0000000140BD5D30(Array_140BD5D30* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140BD5D30 compare);   // 0x0000000140BD5D30

struct Entry_140BCAE90
{
    char unk0x00[0x70];
    unsigned long long nRecord;             // 0x70
    bool bHasRecord;                        // 0x78
    char unk0x79[0x1F];
};
struct Slot_140BCAE90
{
    unsigned long long aValue[0xDA8 / 8];   // 0x000
    bool bHasValue;                         // 0xDA8
};
struct Request_140BCAE90
{
    char unk0x00[0x18];
    unsigned int nId;                       // 0x18
};

struct Store_140BCAE90
{
    char unk0x000[0x1E188];
    Entry_140BCAE90* pEntries;              // 0x01E188
    char unk0x1E190[0xD3B18 - 0x1E190];
    Slot_140BCAE90* pRecords;               // 0x0D3B18
    char unk0xD3B20[0x503940 - 0xD3B20];
    char tByKey[0x10];                      // 0x503940

    __forceinline bool Find(Guard_140BC8ED0* pGuard, unsigned int nId, unsigned long long& nRecord)
    {
        D2_ASSERT(pGuard->mode != 2);
        Message_140BCAE90 tKey;
        tKey.set_id(nId);
        tKey.set_limit(100);
        tKey.set_kind(0x4F5349);
        unsigned long long nWhere;
        void* pFound;
        if (sub_0000000140BD5D30((Array_140BD5D30*)tByKey, &tKey, nWhere, pFound, Bind_140BCAE90(&sub_0000000140BCED30, this)))
        {
            if (pEntries[(unsigned long long)pFound].bHasRecord)
            {
                nRecord = pEntries[(unsigned long long)pFound].nRecord;
                return true;
            }
        }
        return false;
    }

    Optional_140BD6260 sub_0000000140BCAE90(const Request_140BCAE90* pRequest, Guard_140BC8ED0* pGuard);
};

// Looks the request's record up by its id, under the caller's lock, and returns a copy when there is one.
// 0x0000000140BCAE90
Optional_140BD6260 Store_140BCAE90::sub_0000000140BCAE90(const Request_140BCAE90* pRequest, Guard_140BC8ED0* pGuard)
{
    Optional_140BD6260 tResult;
    sub_0000000140BC8ED0(pGuard, (Lock_140BC8ED0*)this);
    unsigned long long nRecord;
    if (Find(pGuard, pRequest->nId, nRecord))
    {
        const Slot_140BCAE90& tSlot = pRecords[nRecord];
        if (tSlot.bHasValue)
            tResult = *(const Record_140B905F0*)tSlot.aValue;
    }
    return tResult;
}
