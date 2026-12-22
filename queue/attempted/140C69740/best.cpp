#include <atomic>
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// Inlined across files (LTCG).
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

// A string with a 0x32-byte inline buffer.
struct String_1407B9370
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x32];                         // 0x18

    void Init()
    {
        pData = aBuffer;
        nSize = 0;
        *pData = 0;
        nCapacity = 0x31;
        bNotOwned = 1;
    }
};
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct Message_00000001411765B0
{
    void sub_00000001411765B0_MergeFrom(const Message_00000001411765B0& from);
};
void sub_00000001411765B0(void* pThis, const void* pFrom);   // 0x00000001411765B0
// iblis: differs MergeFrom, called on this object as the message it derives from

extern const char g_00000001417CBF80[];   // 0x00000001417CBF80

struct Entry_140C69740
{
    const void* pVtbl;                          // 0x00
    void* p08;                                  // 0x08
    std::atomic<int> n10;                       // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
    int n20;                                    // 0x20
    char pad24[4];
    String_1407B9370 tName;                     // 0x28
    int n78;                                    // 0x78
    bool b7C;                                   // 0x7C
    unsigned long long nCreated;                // 0x80
    unsigned long long nUpdated;                // 0x88
    bool b90;                                   // 0x90
    void* p98;                                  // 0x98
};

// Builds an entry named after the given string, merges the given message into it (unless it is the entry itself)
// and stamps it with the current time.
// 0x0000000140C69740
Entry_140C69740* sub_0000000140C69740(Entry_140C69740* pThis, const String_1407B9370* pName, const Entry_140C69740* pFrom)
{
    pThis->pVtbl = g_00000001417CBF80;
    pThis->p08 = nullptr;
    pThis->n14 = 0;
    pThis->n18 = 0;
    pThis->n1C = 0;
    pThis->n20 = 0;
    pThis->n10.store(0, std::memory_order_relaxed);
    pThis->tName.Init();
    pThis->n78 = 0;
    pThis->nCreated = 0;
    pThis->nUpdated = 0;
    pThis->p98 = nullptr;
    pThis->b7C = false;
    pThis->b90 = false;
    if (&pThis->tName != pName)
        sub_0000000140069E00(&pThis->tName, pName->pData, pName->nSize);
    if (pFrom != pThis)
    {
        ((void (*)(Entry_140C69740*))(*(void* const* const*)pThis)[3])(pThis);
        sub_00000001411765B0(pThis, pFrom);
    }
    unsigned long long nNow = TIME_GetNanoseconds();
    pThis->n78 = 0;
    pThis->nUpdated = nNow;
    pThis->nCreated = nNow;
    return pThis;
}
