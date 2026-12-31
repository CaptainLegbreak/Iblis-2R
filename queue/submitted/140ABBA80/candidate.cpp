#include <string.h>

struct SRWLOCK_140ABBA80 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_140ABBA80* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_140ABBA80* pLock);

enum class Result_140ABBA80 : unsigned char
{
    Success = 0,
    Failed = 1,
};

// Sixteen bytes that name a file.
struct Key_140ABBA80
{
    unsigned long long a[2];
};
inline bool operator==(const Key_140ABBA80& a, const Key_140ABBA80& b)
{
    return memcmp(&a, &b, sizeof(a)) == 0;
}
extern const Key_140ABBA80 g_1415C1108;   // 0x00000001415C1108
extern const Key_140ABBA80 g_1415C1348;   // 0x00000001415C1348

class Lock_140ABBA80
{
public:
    explicit Lock_140ABBA80(SRWLOCK_140ABBA80& tLock) : pLock(&tLock) { AcquireSRWLockExclusive(pLock); }
    ~Lock_140ABBA80() { ReleaseSRWLockExclusive(pLock); }

private:
    SRWLOCK_140ABBA80* pLock;
};

// A string with a 23-character local buffer. Bit 0 of the first word marks the local form; the rest of that word
// is the allocator.
struct String_140B54510
{
    unsigned long long nTagged;             // 0x00
    union
    {
        struct
        {
            char* pData;                    // 0x08
            unsigned int nSize;             // 0x10
        };
        struct
        {
            char aLocal[23];                // 0x08
            unsigned char nLocalRemain;     // 0x1F
        };
    };

    bool IsLocal() const { return (nTagged & 1) != 0; }
    void Assign(const char* pText, unsigned int nLength);   // 0x0000000140B54510
    void Assign(const char* pText) { Assign(pText, (unsigned int)strlen(pText)); }
    void SetLocal(unsigned int n) { aLocal[n] = 0; nLocalRemain = (unsigned char)(23 - n); }
    // Empties the text; the storage stays.
    void Clear()
    {
        if (IsLocal())
        {
            nTagged |= 1;
            SetLocal(0);
        }
        else
        {
            nTagged &= ~1ull;
            pData[0] = 0;
            nSize = 0;
        }
    }
};

struct Tact_140ABBA80;
struct Client_140ABBA80;

// The indexes of a content server's archives.
struct Store_140AC8A30
{
    SRWLOCK_140ABBA80 tLock;                // 0x00
    Tact_140ABBA80* pTact;                  // 0x08
    String_140B54510 tFolder;               // 0x10
    char pad_0030[0x20];
    Key_140ABBA80 aConfigKey;               // 0x50

    __forceinline Result_140ABBA80 Start(Tact_140ABBA80* pNewTact, const char* szFolder, const Key_140ABBA80& tKey);
};
unsigned char sub_0000000140AC8A30(Store_140AC8A30* pIndexSet);   // 0x0000000140AC8A30

Result_140ABBA80 Store_140AC8A30::Start(Tact_140ABBA80* pNewTact, const char* szFolder, const Key_140ABBA80& tKey)
{
    Lock_140ABBA80 tHold(tLock);
    pTact = pNewTact;
    tFolder.Assign(szFolder);
    aConfigKey = tKey;
    const Result_140ABBA80 nResult = (Result_140ABBA80)sub_0000000140AC8A30(this);
    if (nResult != Result_140ABBA80::Success)
    {
        pTact = nullptr;
        tFolder.Clear();
        aConfigKey = g_1415C1348;
    }
    return nResult;
}

// What a streaming download is started with.
struct Parameters_140ABBA80
{
    unsigned char nMode;                    // 0x00
    const char* szFolder;                   // 0x08
    char pad_0010[0x18];
    Key_140ABBA80 tConfigKey;               // 0x28
    char pad_0038[0x10];
    int nConnections;                       // 0x48
    const char* szCacheFile;                // 0x50
    char pad_0058[0x0C];
    unsigned int nMaxRequests;              // 0x64
};

struct Queue_140ABBA80;
struct Fetcher_140ABBA80 { char pad_0000[0x1A8]; };
struct Cache_140ABBA80 { char pad_0000[0x48]; };
struct sub_0000000140ABBC20_Obj;
void sub_0000000140ABBC20(sub_0000000140ABBC20_Obj* pThis);   // 0x0000000140ABBC20
Result_140ABBA80 sub_0000000140AC9AF0(const char* szFile, void* pUnused, Cache_140ABBA80* pCache);   // 0x0000000140AC9AF0
Client_140ABBA80* sub_0000000140ABB590(Tact_140ABBA80* pTact, const Parameters_140ABBA80* pParameters);   // 0x0000000140ABB590
Result_140ABBA80 sub_0000000140ACCCA0(Fetcher_140ABBA80* pFetcher, const Parameters_140ABBA80* pParameters, Client_140ABBA80* pClient);   // 0x0000000140ACCCA0

struct Download_140ABBA80
{
    Tact_140ABBA80* pTact;                  // 0x000
    Client_140ABBA80* pClient;              // 0x008
    Fetcher_140ABBA80 tFetcher;             // 0x010
    Store_140AC8A30 tIndexes;            // 0x1B8
    char pad_0218[0x1D0];
    Cache_140ABBA80 tCache;                 // 0x3E8
    char pad_0430[4];
    unsigned int nMaxRequests;              // 0x434
    char pad_0438[4];
    bool bFetcherStarted;                   // 0x43C
    bool bCacheLoaded;                      // 0x43D

    Result_140ABBA80 Start(const Parameters_140ABBA80* pParameters);
};

inline bool IsNullOrEmpty_140ABBA80(const char* szText) { return !szText || !szText[0]; }

// Starts the streaming download when the parameters ask for one: the client, its worker and the archives' indexes.
// 0x0000000140ABBA80
Result_140ABBA80 Download_140ABBA80::Start(const Parameters_140ABBA80* pParameters)
{
    sub_0000000140ABBC20(reinterpret_cast<sub_0000000140ABBC20_Obj*>(this));
    if (!pParameters->nMaxRequests || pParameters->nMode == 2 || !pParameters->nConnections || pParameters->tConfigKey == g_1415C1108)
        return Result_140ABBA80::Success;

    nMaxRequests = pParameters->nMaxRequests;
    Result_140ABBA80 nResult;
    const char* const szCacheFile = pParameters->szCacheFile;
    if (!IsNullOrEmpty_140ABBA80(szCacheFile))
    {
        nResult = sub_0000000140AC9AF0(szCacheFile, nullptr, &tCache);
        if (nResult != Result_140ABBA80::Success)
            return nResult;
        bCacheLoaded = true;
    }
    pClient = sub_0000000140ABB590(pTact, pParameters);
    if (!pClient)
        return Result_140ABBA80::Failed;
    nResult = sub_0000000140ACCCA0(&tFetcher, pParameters, pClient);
    if (nResult != Result_140ABBA80::Success)
        return nResult;
    bFetcherStarted = true;
    if (pParameters->nMode == 1)
        return Result_140ABBA80::Success;
    nResult = tIndexes.Start(pTact, pParameters->szFolder, pParameters->tConfigKey);
    if (nResult != Result_140ABBA80::Success)
    {
        bFetcherStarted = false;
        return nResult;
    }
    return Result_140ABBA80::Success;
}
