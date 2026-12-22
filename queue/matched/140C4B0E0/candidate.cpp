#include "D2Assert.h"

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
struct Store_140C4B0E0;
extern void* g_000000014178FD48[];   // 0x000000014178FD48
void sub_0000000140C4A160();   // 0x0000000140C4A160

struct Bound_140C4B0E0
{
    char aPlaceholders[8];                  // 0x00
    Store_140C4B0E0* pStore;                // 0x08
    Bound_140C4B0E0() {}
    Bound_140C4B0E0(Store_140C4B0E0* p) : pStore(p) {}
};
struct Bind_140C4B0E0
{
    void (*pfnCompare)();                   // 0x00
    Bound_140C4B0E0 tBound;                 // 0x08
    __forceinline Bind_140C4B0E0(const Bind_140C4B0E0& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140C4B0E0(void (*pfn)(), Store_140C4B0E0* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140C4B0E0
{
    const void* pVtbl;                      // 0x00
    Bind_140C4B0E0 tBind;                   // 0x08
    __forceinline Callable_140C4B0E0(const Bind_140C4B0E0& t) : tBind(t) { pVtbl = g_000000014178FD48; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140C51170
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140C51170(const Bind_140C4B0E0& t) { new ((void*)this) Callable_140C4B0E0(t); }
    ~Comparator_140C51170();
    Comparator_140C51170(const Comparator_140C51170&);
};
bool sub_0000000140C51170(Array_140C51170* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140C51170 compare);   // 0x0000000140C51170

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Presence_140C4B0E0;

struct Entry_140C4B0E0
{
    char unk0x00[0x60];
    unsigned long long nPresence;           // 0x60
    bool bHasPresence;                      // 0x68
    char unk0x69[0x98 - 0x69];
};

struct Store_140C4B0E0
{
    char unk0x000[0x1E188];
    Entry_140C4B0E0* pEntries;              // 0x01E188
    char unk0x1E190[0x503940 - 0x1E190];
    char tByKey[0x10];                      // 0x503940

    bool sub_0000000140C4A610(unsigned long long nWhere, unsigned long long& nPresence, Guard_140C44300* pGuard);   // 0x0000000140C4A610
    bool sub_0000000140C4B0E0(const Presence_140C4B0E0* pKey, unsigned long long& nPresence, void* pUnused, Guard_140C44300* pGuard);
};

// Finds the tracked game account's rich presence slot, adding one when it has none; logs when that fails.
// 0x0000000140C4B0E0
bool Store_140C4B0E0::sub_0000000140C4B0E0(const Presence_140C4B0E0* pKey, unsigned long long& nPresence, void* pUnused, Guard_140C44300* pGuard)
{
    D2_ASSERT(pGuard->mode != 2);
    bool bResult = false;
    unsigned long long nWhere;
    void* pFound;
    const char* szError;
    if (!sub_0000000140C51170((Array_140C51170*)tByKey, (void*)pKey, nWhere, pFound, Bind_140C4B0E0(&sub_0000000140C4A160, this)))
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
        if (sub_0000000140C4A610((unsigned long long)pFound, nPresence, pGuard))
        {
            bResult = true;
            goto Done;
        }
        szError = "Attempted to insert into richPresence when full of un-evictable elements";
    }
    sub_0000000140BD1C10("BGSAccountStorage", 4, "<>", 0, szError);
Done:
    return bResult;
}
