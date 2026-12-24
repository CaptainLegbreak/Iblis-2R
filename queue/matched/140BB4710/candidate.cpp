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

struct String_1400357E0
{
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
struct String_0000000140B47220 : String_1400357E0
{
    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
};
void sub_0000000140B53460(const char* szText);   // 0x0000000140B53460
void sub_00000001400648B0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Owner_140BB4710
{
    char unk0x00[0xC0];
    String_1400357E0 tText;                 // 0xC0
};

struct Text_140BB4710
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Record_140BB4710
{
    int nState;                             // 0x00
    bool bFlag;                             // 0x04
    char unk0x05[0xB];
    unsigned long long nTime;               // 0x10
    Owner_140BB4710* pOwner;                // 0x18
    char unk0x20[4];
    int nError;                             // 0x24
};

// The answer to a request came in: stamps the time and the error; on an error logs it and sets the state to 6,
// otherwise hands the text to the owner and sets the state to 5.
// 0x0000000140BB4710
void sub_0000000140BB4710(Record_140BB4710* pRecord, int nError, void* pUnused, const Text_140BB4710* pText)
{
    unsigned long long nNow = TIME_GetNanoseconds();
    pRecord->bFlag = false;
    pRecord->nError = nError;
    pRecord->nTime = nNow;
    if (nError)
    {
        sub_0000000140B53460(String_0000000140B47220("Failed to create BGS session - %u\n", nError).pData);
        pRecord->nState = 6;
    }
    else
    {
        sub_00000001400648B0(&pRecord->pOwner->tText, pText->pData, pText->nSize);
        pRecord->nState = 5;
    }
}
