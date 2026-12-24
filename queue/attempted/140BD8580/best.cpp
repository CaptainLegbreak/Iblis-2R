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


struct UnknownFields_140BD8580
{
    void* pFields;                          // 0x00

    UnknownFields_140BD8580() : pFields(nullptr) {}
    ~UnknownFields_140BD8580();   // 0x0000000140A02FE0
};
extern void* g_00000001416DE220[];   // 0x00000001416DE220

// A generated protobuf message: three numbers.
struct Message_140BD8580
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140BD8580 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18
    unsigned int& nId() { return aFields[0]; }
    unsigned int& nKind() { return aFields[1]; }
    unsigned int& nLimit() { return aFields[2]; }

    __forceinline Message_140BD8580() : pVtbl(g_00000001416DE220) { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_140BD8580() { pVtbl = g_00000001416DE220; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; nId() = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; nKind() = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; nLimit() = n; }
};

struct Array_140BD5D30;
struct Store_140BD8580;
extern void* g_00000001416A27A8[];   // 0x00000001416A27A8
void sub_0000000140BCED30();   // 0x0000000140BCED30

struct Bound_140BD8580
{
    char aPlaceholders[8];                  // 0x00
    Store_140BD8580* pStore;                // 0x08
    Bound_140BD8580() {}
    Bound_140BD8580(Store_140BD8580* p) : pStore(p) {}
};
struct Bind_140BD8580
{
    void (*pfnCompare)();                   // 0x00
    Bound_140BD8580 tBound;                 // 0x08
    __forceinline Bind_140BD8580(const Bind_140BD8580& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140BD8580(void (*pfn)(), Store_140BD8580* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140BD8580
{
    const void* pVtbl;                      // 0x00
    Bind_140BD8580 tBind;                   // 0x08
    __forceinline Callable_140BD8580(const Bind_140BD8580& t) : tBind(t) { pVtbl = g_00000001416A27A8; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140BD5D30
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140BD5D30(const Bind_140BD8580& t) { new ((void*)this) Callable_140BD8580(t); }
    ~Comparator_140BD5D30();
    Comparator_140BD5D30(const Comparator_140BD5D30&);
};
bool sub_0000000140BD5D30(Array_140BD5D30* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140BD5D30 compare);   // 0x0000000140BD5D30

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long nReleaseCount, long* pPreviousCount);
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Pending_140BD4C30;
void sub_0000000140BD4C30(Pending_140BD4C30* pArray);   // 0x0000000140BD4C30

struct Handle_140BD8580
{
    char aData[0x38];
};
struct Pending_140BD8580
{
    Handle_140BD8580* pData;                // 0x00
    unsigned long long nCount;              // 0x08
};

struct Entry_140BD8580
{
    char unk0x00[0x15];
    bool bSubscribed;                       // 0x15
    bool bPending;                          // 0x16
    char unk0x17[0x90 - 0x17];
    bool bActive;                           // 0x90
    char unk0x91[0x98 - 0x91];
};

struct Lock_140BD8580
{
    void* pSrw;                             // 0x00
    unsigned long long nReaders;            // 0x08
    void* hSemaphore;                       // 0x10
};

struct Store_140BD8580
{
    Lock_140BD8580 tLock;                   // 0x000000
    char unk0x18[0x1E188 - 0x18];
    Entry_140BD8580* pEntries;              // 0x01E188
    char unk0x1E190[0x4F9318 - 0x1E190];
    unsigned long long nSubscribedTime;     // 0x4F9318
    Pending_140BD8580 tPending;             // 0x4F9320
    char unk0x4F9330[0x4F97B0 - 0x4F9330];
    unsigned long long nSubscribed;         // 0x4F97B0
    char unk0x4F97B8[0x503940 - 0x4F97B8];
    char tByKey[0x10];                      // 0x503940
};

struct WriteLock_140BD8580
{
    Lock_140BD8580* pLock;
    WriteLock_140BD8580(Lock_140BD8580* p) : pLock(p) { WaitForSingleObject(pLock->hSemaphore, 0xFFFFFFFF); }
    ~WriteLock_140BD8580() { ReleaseSemaphore(pLock->hSemaphore, 1, nullptr); }
};

struct Status_140BD8580
{
    unsigned int nError;                    // 0x00
};

// The callback of the unsubscription from the game account handles: under the store's write lock, marks every pending
// account that the store tracks as unsubscribed, empties the pending list and stamps the time.
struct Unsubscribed_140BD8580
{
    const void* pVtbl;                      // 0x00
    Store_140BD8580* pStore;                // 0x08

    void operator()(const Status_140BD8580& tStatus);
};

// 0x0000000140BD8580
void Unsubscribed_140BD8580::operator()(const Status_140BD8580& tStatus)
{
    const unsigned int nError = tStatus.nError;
    if (nError)
        sub_0000000140B57020("BGSAccountStorage", 4, "<>", 0, "Failed to unsubscribe from game account handles due to error: %u", nError);
    WriteLock_140BD8580 tLock(&pStore->tLock);
    if (!nError)
    {
        for (unsigned long long i = 0; i < pStore->tPending.nCount; ++i)
        {
            unsigned long long nWhere;
            void* pFound;
            if (sub_0000000140BD5D30((Array_140BD5D30*)pStore->tByKey, &pStore->tPending.pData[i], nWhere, pFound, Bind_140BD8580(&sub_0000000140BCED30, pStore)))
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
    sub_0000000140BD4C30((Pending_140BD4C30*)&pStore->tPending);
    pStore->nSubscribedTime = TIME_GetNanoseconds();
}
