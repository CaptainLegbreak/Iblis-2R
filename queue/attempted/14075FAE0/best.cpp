#include <string.h>
#include <new>

extern "C" const char* __cdecl FOG_GetReturnAddress();   // 0x000000014074FF70
void FOG_DisplayHalt(int nCategory, const char* szMessage, const char* pReturnAddress, int nLine);   // 0x000000014074FB60
extern "C" [[noreturn]] void __cdecl exit(int nCode);   // 0x00000001414E7F88
extern const char g_0000000141568C30[];   // 0x0000000141568C30
#define D2_ASSERT(expr) if (!(expr)) { FOG_DisplayHalt(6, g_0000000141568C30, FOG_GetReturnAddress(), 0); exit(-1); }

typedef unsigned __int64 uint64_t;
typedef unsigned int uint32_t;
typedef char* va_list;

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;                      // 0x00
};
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}
inline char* NewText(unsigned long long nSize) { return (char*)GetAllocator()->Alloc(nSize ? nSize : 1, 0x10); }

struct D2FileTimeStrc
{
    uint32_t dwLowDateTime;                 // 0x00
    uint32_t dwHighDateTime;                // 0x04
};
union D2LargeTimeStrc
{
    struct
    {
        uint32_t dwLow;                     // 0x00
        uint32_t dwHigh;                    // 0x04
    };
    uint64_t qwValue;                       // 0x00
};
struct D2LogDateStrc
{
    int nUnused;                            // 0x00
    int nSecond;                            // 0x04
    int nMinute;                            // 0x08
    int nHour;                              // 0x0C
    int nDay;                               // 0x10
    int nMonth;                             // 0x14
    int nYear;                              // 0x18
    int nWeekDay;                           // 0x1C
    int nYearDay;                           // 0x20
    int nDST;                               // 0x24
};
struct D2TimeZoneInfoStrc
{
    int nBias;                              // 0x00
    char unk0x04[0xAC - 0x04];
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetTimeZoneInformation(D2TimeZoneInfoStrc* pTimeZoneInfo);
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
D2LogDateStrc sub_0000000140B4E020(uint64_t nTime, int nBias);   // 0x0000000140B4E020
extern int gnTimeZoneBias;   // 0x0000000141C44230

inline uint64_t LOGMANAGER_GetTime()
{
    D2FileTimeStrc tFileTime;
    g_0000000141C2D868(&tFileTime);
    D2LargeTimeStrc tTime;
    tTime.dwHigh = tFileTime.dwHighDateTime;
    tTime.dwLow = tFileTime.dwLowDateTime;
    return (tTime.qwValue - 0x19DB1DED53E8000) * 100;
}
inline int LOGMANAGER_GetTimeZoneBias()
{
    if (gnTimeZoneBias == -1)
    {
        D2TimeZoneInfoStrc tTimeZoneInfo = {};
        const unsigned long nDaylight = GetTimeZoneInformation(&tTimeZoneInfo);
        int nBias = tTimeZoneInfo.nBias;
        if (nDaylight == 2)
            nBias -= 60;
        gnTimeZoneBias = -nBias;
    }
    return gnTimeZoneBias;
}

struct BufferWriter_140B474D0
{
    void** pVtbl;                           // 0x00
    char* pBegin;                           // 0x08
    char* pCursor;                          // 0x10
    unsigned long long nCapacity;           // 0x18

    BufferWriter_140B474D0(char* pBuffer, unsigned long long nSize);
    // Ends the text, cutting it where it doesn't fit, and returns its length.
    int Finish()
    {
        unsigned long long nLength = pCursor - pBegin;
        if (nLength >= nCapacity)
        {
            pCursor = pBegin + nCapacity - 1;
            nLength = nCapacity - 1;
        }
        *pCursor = 0;
        return (int)nLength;
    }
};
extern void* g_000000014169BD98[];   // 0x000000014169BD98
void sub_0000000140B47700(const char* szFormat, void* pArgs, void* pLocale, BufferWriter_140B474D0* pBuffer);   // 0x0000000140B47700
inline BufferWriter_140B474D0::BufferWriter_140B474D0(char* pBuffer, unsigned long long nSize) : pVtbl(g_000000014169BD98), pBegin(pBuffer), pCursor(pBuffer), nCapacity(nSize) {}

template <unsigned long long N>
inline int FormatV(char (&szBuffer)[N], const char* szFormat, void* pArgs)
{
    if (!szFormat)
        return -1;
    BufferWriter_140B474D0 tWriter(szBuffer, N);
    sub_0000000140B47700(szFormat, pArgs, nullptr, &tWriter);
    return tWriter.Finish();
}
int sub_000000014005FAE0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x000000014005FAE0
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80

__forceinline void SStrCopy(char* szDest, unsigned long long nSize, const char* szSource)
{
    const unsigned long long nSource = strlen(szSource);
    if (nSize)
    {
        const unsigned long long nLength = nSource < nSize - 1 ? nSource : nSize - 1;
        memcpy(szDest, szSource, nLength);
        szDest[nLength] = 0;
    }
}

// A line that waits to be written: the log's name and the text, one behind the other in one block.
struct Message_14075FAE0
{
    int nKind;                              // 0x00
    int bFlag;                              // 0x04
    D2LogDateStrc tDate;                    // 0x08
    char* pData;                            // 0x30

    __forceinline Message_14075FAE0() : pData(nullptr) {}
    __forceinline Message_14075FAE0(Message_14075FAE0&& t) : nKind(t.nKind), bFlag(t.bFlag), tDate(t.tDate), pData(t.pData) { t.pData = nullptr; }
    __forceinline ~Message_14075FAE0()
    {
        if (pData)
            GetAllocator()->Free(pData);
    }
};
struct Entry_140760A90
{
    Message_14075FAE0 tMessage;             // 0x00
};
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern _RTL_SRWLOCK g_0000000141D3AF00;   // 0x0000000141D3AF00
extern unsigned long long g_0000000141D3AEE8;   // 0x0000000141D3AEE8: the number of blocks
extern unsigned long long g_0000000141D3AEF0;   // 0x0000000141D3AEF0: the first message
extern unsigned long long g_0000000141D3AEF8;   // 0x0000000141D3AEF8: the number of messages
void sub_0000000140760970();   // 0x0000000140760970
Entry_140760A90* sub_0000000140760A90(void* pThis, unsigned long long nIndex);   // 0x0000000140760A90

inline void PushBack(Message_14075FAE0&& tMessage)
{
    if (((g_0000000141D3AEF0 + g_0000000141D3AEF8) & 7) == 0 && g_0000000141D3AEE8 <= (g_0000000141D3AEF8 + 8) >> 3)
        sub_0000000140760970();
    const unsigned long long nIndex = g_0000000141D3AEF0 + g_0000000141D3AEF8;
    ++g_0000000141D3AEF8;
    new (sub_0000000140760A90(nullptr, nIndex)) Message_14075FAE0((Message_14075FAE0&&)tMessage);
}

extern bool g_0000000141E0ABBC;   // 0x0000000141E0ABBC
extern int g_0000000141E0A8AC;   // 0x0000000141E0A8AC

// Formats a line and hands it, with the log's name and the time, to the thread that writes the logs.
// 0x000000014075FAE0
void LOGMANAGER_WriteLogV(const char* szLogName, int nArg2, int nArg3, const char* szFormat, va_list args)
{
    if (g_0000000141E0ABBC || !g_0000000141E0A8AC)
        return;
    char szText[4096];
    if (FormatV(szText, szFormat, args) < 0)
        sub_000000014005FAE0(szText, (void*)sizeof(szText), "Bad message: format string is '%s'", szFormat);
    szText[sizeof(szText) - 1] = 0;
    if (nArg3 == 1)
        sub_0000000140B4BB80(szText, sizeof(szText), "\n");
    unsigned long long nTotal = 0;
    const unsigned long long nName = strlen(szLogName) + 1;
    nTotal += nName;
    const unsigned long long nText = strlen(szText) + 1;
    nTotal += nText;
    Message_14075FAE0 tMessage;
    tMessage.nKind = 1;
    tMessage.bFlag = nArg2 == 1;
    const uint64_t nTime = LOGMANAGER_GetTime();
    tMessage.tDate = sub_0000000140B4E020(nTime, LOGMANAGER_GetTimeZoneBias());
    tMessage.pData = NewText(nTotal);
    char* p = tMessage.pData;
    char* sz = tMessage.pData;
    p += nName;
    SStrCopy(sz, nName, szLogName);
    sz += nName;
    p += nText;
    SStrCopy(sz, nTotal, szText);
    D2_ASSERT(p == tMessage.pData + nTotal);
    AcquireSRWLockExclusive(&g_0000000141D3AF00);
    PushBack((Message_14075FAE0&&)tMessage);
    ReleaseSRWLockExclusive(&g_0000000141D3AF00);
}
