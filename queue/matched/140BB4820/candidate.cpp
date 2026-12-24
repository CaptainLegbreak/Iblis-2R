// Resets a timer-like record: clears its flag, stamps the current time in nanoseconds, empties the owner's text
// at +0xC0 and sets the state to 0.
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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct Owner_140BB4820
{
    char unk0x00[0xC0];
    char tText[0x20];                       // 0xC0
};

struct Record_140BB4820
{
    int nState;                             // 0x00
    bool bFlag;                             // 0x04
    char unk0x05[0xB];
    unsigned long long nTime;               // 0x10
    Owner_140BB4820* pOwner;                // 0x18
};

// 0x0000000140BB4820
void sub_0000000140BB4820(Record_140BB4820* pRecord)
{
    unsigned long long nNow = TIME_GetNanoseconds();
    pRecord->bFlag = false;
    pRecord->nTime = nNow;
    Owner_140BB4820* pOwner = pRecord->pOwner;
    {
        String_1400357E0 tEmpty("", 0);
        ((String_1400357E0*)(pOwner->tText))->assign(tEmpty.pData, tEmpty.nSize);
    }
    pRecord->nState = 0;
}
