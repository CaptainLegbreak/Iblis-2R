// Resets a timer-like record: clears its flag, stamps the current time in nanoseconds, empties the owner's text
// at +0xC0 and sets the state to 0.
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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct Owner_140C2F780
{
    char unk0x00[0xC0];
    char tText[0x20];                       // 0xC0
};

struct Record_140C2F780
{
    int nState;                             // 0x00
    bool bFlag;                             // 0x04
    char unk0x05[0xB];
    unsigned long long nTime;               // 0x10
    Owner_140C2F780* pOwner;                // 0x18
};

// 0x0000000140C2F780
void sub_0000000140C2F780(Record_140C2F780* pRecord)
{
    unsigned long long nNow = TIME_GetNanoseconds();
    pRecord->bFlag = false;
    pRecord->nTime = nNow;
    Owner_140C2F780* pOwner = pRecord->pOwner;
    {
        String_140035890 tEmpty(g_00000001415F6C40, 0);
        sub_0000000140069E00(pOwner->tText, tEmpty.pData, tEmpty.nSize);
    }
    pRecord->nState = 0;
}
