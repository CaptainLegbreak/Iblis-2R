#include "D2Assert.h"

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
struct Store_140BCFCB0;
extern void* g_00000001416A27A8[];   // 0x00000001416A27A8
void sub_0000000140BCED30();   // 0x0000000140BCED30

struct Bound_140BCFCB0
{
    char aPlaceholders[8];                  // 0x00
    Store_140BCFCB0* pStore;                // 0x08
    Bound_140BCFCB0() {}
    Bound_140BCFCB0(Store_140BCFCB0* p) : pStore(p) {}
};
struct Bind_140BCFCB0
{
    void (*pfnCompare)();                   // 0x00
    Bound_140BCFCB0 tBound;                 // 0x08
    __forceinline Bind_140BCFCB0(const Bind_140BCFCB0& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140BCFCB0(void (*pfn)(), Store_140BCFCB0* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140BCFCB0
{
    const void* pVtbl;                      // 0x00
    Bind_140BCFCB0 tBind;                   // 0x08
    __forceinline Callable_140BCFCB0(const Bind_140BCFCB0& t) : tBind(t) { pVtbl = g_00000001416A27A8; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140BD5D30
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140BD5D30(const Bind_140BCFCB0& t) { new ((void*)this) Callable_140BCFCB0(t); }
    ~Comparator_140BD5D30();
    Comparator_140BD5D30(const Comparator_140BD5D30&);
};
bool sub_0000000140BD5D30(Array_140BD5D30* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140BD5D30 compare);   // 0x0000000140BD5D30

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Presence_140BCFCB0;

struct Entry_140BCFCB0
{
    char unk0x00[0x60];
    unsigned long long nPresence;           // 0x60
    bool bHasPresence;                      // 0x68
    char unk0x69[0x98 - 0x69];
};

struct Store_140BCFCB0
{
    char unk0x000[0x1E188];
    Entry_140BCFCB0* pEntries;              // 0x01E188
    char unk0x1E190[0x503940 - 0x1E190];
    char tByKey[0x10];                      // 0x503940

    bool sub_0000000140BCF1E0(unsigned long long nWhere, unsigned long long& nPresence, Guard_140BC8ED0* pGuard);   // 0x0000000140BCF1E0
    bool sub_0000000140BCFCB0(const Presence_140BCFCB0* pKey, unsigned long long& nPresence, void* pUnused, Guard_140BC8ED0* pGuard);
};

// Finds the tracked game account's rich presence slot, adding one when it has none; logs when that fails.
// 0x0000000140BCFCB0
bool Store_140BCFCB0::sub_0000000140BCFCB0(const Presence_140BCFCB0* pKey, unsigned long long& nPresence, void* pUnused, Guard_140BC8ED0* pGuard)
{
    D2_ASSERT(pGuard->mode != 2);
    bool bResult = false;
    unsigned long long nWhere;
    void* pFound;
    const char* szError;
    if (!sub_0000000140BD5D30((Array_140BD5D30*)tByKey, (void*)pKey, nWhere, pFound, Bind_140BCFCB0(&sub_0000000140BCED30, this)))
    {
        szError = "Attempted to get and insert presence for non-tracked game account";
    }
    else
    {
        if (pEntries[(unsigned long long)pFound].bHasPresence)
        {
            nPresence = pEntries[(unsigned long long)pFound].nPresence;
            bResult = true;
            goto Done;
        }
        if (sub_0000000140BCF1E0((unsigned long long)pFound, nPresence, pGuard))
        {
            bResult = true;
            goto Done;
        }
        szError = "Attempted to insert into richPresence when full of un-evictable elements";
    }
    sub_0000000140B57020("BGSAccountStorage", 4, "<>", 0, szError);
Done:
    return bResult;
}
