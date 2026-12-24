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


struct UnknownFields_140C53980
{
    void* pFields;                          // 0x00

    UnknownFields_140C53980() : pFields(nullptr) {}
    ~UnknownFields_140C53980();   // 0x0000000140A7CCF0
};
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// A generated protobuf message: three numbers.
struct Message_140C53980
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140C53980 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18
    unsigned int& nId() { return aFields[0]; }
    unsigned int& nKind() { return aFields[1]; }
    unsigned int& nLimit() { return aFields[2]; }

    __forceinline Message_140C53980() : pVtbl(g_00000001417CBF80) { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_140C53980() { pVtbl = g_00000001417CBF80; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; nId() = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; nKind() = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; nLimit() = n; }
};

struct Array_140C51170;
struct Store_140C53980;
extern void* g_000000014178FD48[];   // 0x000000014178FD48
void sub_0000000140C4A160();   // 0x0000000140C4A160

struct Bound_140C53980
{
    char aPlaceholders[8];                  // 0x00
    Store_140C53980* pStore;                // 0x08
    Bound_140C53980() {}
    Bound_140C53980(Store_140C53980* p) : pStore(p) {}
};
struct Bind_140C53980
{
    void (*pfnCompare)();                   // 0x00
    Bound_140C53980 tBound;                 // 0x08
    __forceinline Bind_140C53980(const Bind_140C53980& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140C53980(void (*pfn)(), Store_140C53980* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140C53980
{
    const void* pVtbl;                      // 0x00
    Bind_140C53980 tBind;                   // 0x08
    __forceinline Callable_140C53980(const Bind_140C53980& t) : tBind(t) { pVtbl = g_000000014178FD48; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140C51170
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140C51170(const Bind_140C53980& t) { new ((void*)this) Callable_140C53980(t); }
    ~Comparator_140C51170();
    Comparator_140C51170(const Comparator_140C51170&);
};
bool sub_0000000140C51170(Array_140C51170* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140C51170 compare);   // 0x0000000140C51170

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long nReleaseCount, long* pPreviousCount);
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Pending_140C50070;
void sub_0000000140C50070(Pending_140C50070* pArray);   // 0x0000000140C50070

struct Handle_140C53980
{
    char aData[0x38];
};
struct Pending_140C53980
{
    Handle_140C53980* pData;                // 0x00
    unsigned long long nCount;              // 0x08
};

struct Entry_140C53980
{
    char unk0x00[0x15];
    bool bSubscribed;                       // 0x15
    bool bPending;                          // 0x16
    char unk0x17[0x90 - 0x17];
    bool bActive;                           // 0x90
    char unk0x91[0x98 - 0x91];
};

struct Lock_140C53980
{
    void* pSrw;                             // 0x00
    unsigned long long nReaders;            // 0x08
    void* hSemaphore;                       // 0x10
};

struct Store_140C53980
{
    Lock_140C53980 tLock;                   // 0x000000
    char unk0x18[0x1E188 - 0x18];
    Entry_140C53980* pEntries;              // 0x01E188
    char unk0x1E190[0x4F9318 - 0x1E190];
    unsigned long long nSubscribedTime;     // 0x4F9318
    Pending_140C53980 tPending;             // 0x4F9320
    char unk0x4F9330[0x4F97B0 - 0x4F9330];
    unsigned long long nSubscribed;         // 0x4F97B0
    char unk0x4F97B8[0x503940 - 0x4F97B8];
    char tByKey[0x10];                      // 0x503940
};

struct WriteLock_140C53980
{
    Lock_140C53980* pLock;
    WriteLock_140C53980(Lock_140C53980* p) : pLock(p) { WaitForSingleObject(pLock->hSemaphore, 0xFFFFFFFF); }
    ~WriteLock_140C53980() { ReleaseSemaphore(pLock->hSemaphore, 1, nullptr); }
};

struct Status_140C53980
{
    unsigned int nError;                    // 0x00
};

// The callback of the unsubscription from the game account handles: under the store's write lock, marks every pending
// account that the store tracks as unsubscribed, empties the pending list and stamps the time.
struct Unsubscribed_140C53980
{
    const void* pVtbl;                      // 0x00
    Store_140C53980* pStore;                // 0x08

    void operator()(const Status_140C53980& tStatus);
};

// 0x0000000140C53980
void Unsubscribed_140C53980::operator()(const Status_140C53980& tStatus)
{
    const unsigned int nError = tStatus.nError;
    if (nError)
        sub_0000000140BD1C10("BGSAccountStorage", 4, "<>", 0, "Failed to unsubscribe from game account handles due to error: %u", nError);
    WriteLock_140C53980 tLock(&pStore->tLock);
    if (!nError)
    {
        for (unsigned long long i = 0; i < pStore->tPending.nCount; ++i)
        {
            unsigned long long nWhere;
            void* pFound;
            if (sub_0000000140C51170((Array_140C51170*)pStore->tByKey, &pStore->tPending.pData[i], nWhere, pFound, Bind_140C53980(&sub_0000000140C4A160, pStore)))
            {
                const unsigned long long nFound = (unsigned long long)pFound;
                if (pStore->pEntries[nFound].bActive)
                {
                    pStore->pEntries[nFound].bSubscribed = false;
                    pStore->pEntries[nFound].bPending = false;
                    --pStore->nSubscribed;
                }
            }
        }
    }
    sub_0000000140C50070((Pending_140C50070*)&pStore->tPending);
    pStore->nSubscribedTime = TIME_GetNanoseconds();
}
