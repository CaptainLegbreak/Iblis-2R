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


struct UnknownFields_140C4B200
{
    void* pFields;                          // 0x00

    UnknownFields_140C4B200() : pFields(nullptr) {}
    ~UnknownFields_140C4B200();   // 0x0000000140A7CCF0
};
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// A generated protobuf message: three numbers.
struct Message_140C4B200
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140C4B200 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18
    unsigned int& nId() { return aFields[0]; }
    unsigned int& nKind() { return aFields[1]; }
    unsigned int& nLimit() { return aFields[2]; }

    __forceinline Message_140C4B200() : pVtbl(g_00000001417CBF80) { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_140C4B200() { pVtbl = g_00000001417CBF80; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; nId() = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; nKind() = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; nLimit() = n; }
};

struct Array_140C51170;
struct Store_140C4B200;
extern void* g_000000014178FD48[];   // 0x000000014178FD48
void sub_0000000140C4A160();   // 0x0000000140C4A160

struct Bound_140C4B200
{
    char aPlaceholders[8];                  // 0x00
    Store_140C4B200* pStore;                // 0x08
    Bound_140C4B200() {}
    Bound_140C4B200(Store_140C4B200* p) : pStore(p) {}
};
struct Bind_140C4B200
{
    void (*pfnCompare)();                   // 0x00
    Bound_140C4B200 tBound;                 // 0x08
    __forceinline Bind_140C4B200(const Bind_140C4B200& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140C4B200(void (*pfn)(), Store_140C4B200* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140C4B200
{
    const void* pVtbl;                      // 0x00
    Bind_140C4B200 tBind;                   // 0x08
    __forceinline Callable_140C4B200(const Bind_140C4B200& t) : tBind(t) { pVtbl = g_000000014178FD48; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140C51170
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140C51170(const Bind_140C4B200& t) { new ((void*)this) Callable_140C4B200(t); }
    ~Comparator_140C51170();
    Comparator_140C51170(const Comparator_140C51170&);
};
bool sub_0000000140C51170(Array_140C51170* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140C51170 compare);   // 0x0000000140C51170

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Entry_140C4B200
{
    char unk0x00[0x80];
    unsigned long long nGameInfo;           // 0x80
    bool bHasGameInfo;                      // 0x88
    char unk0x89[0x98 - 0x89];
};

struct Store_140C4B200
{
    char unk0x000[0x1E188];
    Entry_140C4B200* pEntries;              // 0x01E188
    char unk0x1E190[0x503940 - 0x1E190];
    char tByKey[0x10];                      // 0x503940

    bool sub_0000000140C4A8D0(unsigned long long nWhere, unsigned long long& nGameInfo, Guard_140C44300* pGuard);   // 0x0000000140C4A8D0
    bool sub_0000000140C4B200(unsigned int nId, unsigned long long& nGameInfo, void* pUnused, Guard_140C44300* pGuard);
};

// Finds the game info slot of a tracked game account, adding one when it has none; logs when the account is not tracked
// or no slot can be freed.
// 0x0000000140C4B200
bool Store_140C4B200::sub_0000000140C4B200(unsigned int nId, unsigned long long& nGameInfo, void* pUnused, Guard_140C44300* pGuard)
{
    D2_ASSERT(pGuard->mode != 2);
    bool bResult = false;
    Message_140C4B200 tKey;
    tKey.set_id(nId);
    tKey.set_limit(100);
    tKey.set_kind(0x4F5349);
    unsigned long long nWhere;
    void* pFound;
    const char* szError;
    if (!sub_0000000140C51170((Array_140C51170*)tByKey, &tKey, nWhere, pFound, Bind_140C4B200(&sub_0000000140C4A160, this)))
    {
        szError = "Attempted to get and insert presence for non-tracked game account";
    }
    else
    {
        if (pEntries[(unsigned long long)pFound].bHasGameInfo)
        {
            nGameInfo = pEntries[(unsigned long long)pFound].nGameInfo;
            bResult = true;
            goto Done;
        }
        if (sub_0000000140C4A8D0((unsigned long long)pFound, nGameInfo, pGuard))
        {
            bResult = true;
            goto Done;
        }
        szError = "Attempted to insert into gameInfo when full of un-evictable elements";
    }
    sub_0000000140BD1C10("BGSAccountStorage", 4, "<>", 0, szError);
Done:
    return bResult;
}
