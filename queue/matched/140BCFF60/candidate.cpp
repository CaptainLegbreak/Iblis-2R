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


struct UnknownFields_140BCFF60
{
    void* pFields;                          // 0x00

    UnknownFields_140BCFF60() : pFields(nullptr) {}
    ~UnknownFields_140BCFF60();   // 0x0000000140A02FE0
};
extern void* g_00000001416DE220[];   // 0x00000001416DE220

// A generated protobuf message: three numbers.
struct Message_140BCFF60
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140BCFF60 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18
    unsigned int& nId() { return aFields[0]; }
    unsigned int& nKind() { return aFields[1]; }
    unsigned int& nLimit() { return aFields[2]; }

    __forceinline Message_140BCFF60() : pVtbl(g_00000001416DE220) { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_140BCFF60() { pVtbl = g_00000001416DE220; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; nId() = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; nKind() = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; nLimit() = n; }
};

struct Array_140BD5D30;
struct Store_140BCFF60;
extern void* g_00000001416A27A8[];   // 0x00000001416A27A8
void sub_0000000140BCED30();   // 0x0000000140BCED30

struct Bound_140BCFF60
{
    char aPlaceholders[8];                  // 0x00
    Store_140BCFF60* pStore;                // 0x08
    Bound_140BCFF60() {}
    Bound_140BCFF60(Store_140BCFF60* p) : pStore(p) {}
};
struct Bind_140BCFF60
{
    void (*pfnCompare)();                   // 0x00
    Bound_140BCFF60 tBound;                 // 0x08
    __forceinline Bind_140BCFF60(const Bind_140BCFF60& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140BCFF60(void (*pfn)(), Store_140BCFF60* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140BCFF60
{
    const void* pVtbl;                      // 0x00
    Bind_140BCFF60 tBind;                   // 0x08
    __forceinline Callable_140BCFF60(const Bind_140BCFF60& t) : tBind(t) { pVtbl = g_00000001416A27A8; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140BD5D30
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140BD5D30(const Bind_140BCFF60& t) { new ((void*)this) Callable_140BCFF60(t); }
    ~Comparator_140BD5D30();
    Comparator_140BD5D30(const Comparator_140BD5D30&);
};
bool sub_0000000140BD5D30(Array_140BD5D30* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140BD5D30 compare);   // 0x0000000140BD5D30

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Entry_140BCFF60
{
    char unk0x00[0x70];
    unsigned long long nCharacterInfo;      // 0x70
    bool bHasCharacterInfo;                 // 0x78
    char unk0x79[0x98 - 0x79];
};

struct Store_140BCFF60
{
    char unk0x000[0x1E188];
    Entry_140BCFF60* pEntries;              // 0x01E188
    char unk0x1E190[0x503940 - 0x1E190];
    char tByKey[0x10];                      // 0x503940

    bool sub_0000000140BCF750(unsigned long long nWhere, unsigned long long& nCharacterInfo, Guard_140BC8ED0* pGuard);   // 0x0000000140BCF750
    bool sub_0000000140BCFF60(unsigned int nId, unsigned long long& nCharacterInfo, bool bInsert, Guard_140BC8ED0* pGuard);
};

// Finds the character info slot of a tracked game account; with bInsert it adds one when there is none, and logs when
// the account is not tracked or no slot can be freed.
// 0x0000000140BCFF60
bool Store_140BCFF60::sub_0000000140BCFF60(unsigned int nId, unsigned long long& nCharacterInfo, bool bInsert, Guard_140BC8ED0* pGuard)
{
    D2_ASSERT(pGuard->mode != 2);
    bool bResult = false;
    Message_140BCFF60 tKey;
    tKey.set_id(nId);
    tKey.set_limit(100);
    tKey.set_kind(0x4F5349);
    unsigned long long nWhere;
    void* pFound;
    const char* szError;
    if (!sub_0000000140BD5D30((Array_140BD5D30*)tByKey, &tKey, nWhere, pFound, Bind_140BCFF60(&sub_0000000140BCED30, this)))
    {
        if (!bInsert)
            goto Done;
        szError = "Attempted to get and insert presence for non-tracked game account";
    }
    else
    {
        if (pEntries[(unsigned long long)pFound].bHasCharacterInfo)
        {
            nCharacterInfo = pEntries[(unsigned long long)pFound].nCharacterInfo;
            bResult = true;
            goto Done;
        }
        if (!bInsert)
            goto Done;
        if (sub_0000000140BCF750((unsigned long long)pFound, nCharacterInfo, pGuard))
        {
            bResult = true;
            goto Done;
        }
        szError = "Attempted to insert into characterInfo when full of un-evictable elements";
    }
    sub_0000000140B57020("BGSAccountStorage", 4, "<>", 0, szError);
Done:
    return bResult;
}
