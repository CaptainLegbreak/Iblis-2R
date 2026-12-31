#include <new>
#include <cstring>
#include <atomic>
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// Inlined across files (LTCG).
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

// A string with a 0x32-byte inline buffer.
struct String_1407496C0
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
// The text an entry is made from, as one pointer by value.
struct NameRef_140BEE2F0
{
    const String_1407496C0* p;                  // 0x00
};
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength); // 0x00000001400648B0
};

struct Message_00000001410F2100
{
    void sub_00000001410F2100_MergeFrom(const Message_00000001410F2100& from);
};
void MergeFrom(void* pThis, const void* pFrom);   // 0x00000001410F2100
// iblis: differs MergeFrom, called on this object as the message it derives from

extern void* g_00000001416DE220[];   // 0x00000001416DE220

struct Entry_140BEE2F0
{
    const void* pVtbl;                          // 0x00
    void* p08;                                  // 0x08
    std::atomic<int> n10;                       // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
    int n20;                                    // 0x20
    char pad24[4];
    String_1407496C0 tName;                     // 0x28
    int n78;                                    // 0x78
    bool b7C;                                   // 0x7C
    unsigned long long nCreated;                // 0x80
    unsigned long long nUpdated;                // 0x88
    bool b90;                                   // 0x90
    void* p98;                                  // 0x98
};

// Builds an entry named after the given string, merges the given message into it (unless it is the entry itself)
// and stamps it with the current time.
// 0x0000000140BEE2F0
Entry_140BEE2F0* sub_0000000140BEE2F0(Entry_140BEE2F0* pThis, NameRef_140BEE2F0 tName, const Entry_140BEE2F0* pFrom)
{
    const String_1407496C0* const pName = tName.p;
    pThis->pVtbl = g_00000001416DE220;
    pThis->p08 = nullptr;
    pThis->n14 = 0;
    pThis->n18 = 0;
    pThis->n1C = 0;
    pThis->n20 = 0;
    new (&pThis->n10) std::atomic<int>{};
    pThis->tName.Init();
    pThis->n78 = 0;
    pThis->nCreated = 0;
    pThis->nUpdated = 0;
    pThis->p98 = nullptr;
    pThis->b7C = false;
    pThis->b90 = false;
    if (&pThis->tName != pName)
        reinterpret_cast<String_1400357E0*>(&pThis->tName)->assign(pName->pData, pName->nSize);
    if (pFrom != pThis)
    {
        ((void (*)(Entry_140BEE2F0*))(*(void* const* const*)pThis)[3])(pThis);
        MergeFrom(pThis, pFrom);
    }
    const unsigned long long& nNow = TIME_GetNanoseconds();
    pThis->n78 = 0;
    pThis->nUpdated = nNow;
    pThis->nCreated = nNow;
    return pThis;
}
