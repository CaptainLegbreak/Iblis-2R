// Restarts the frame clocks: stamps the start time and, for each clock the object has, calls its two enable slots,
// stamps its first start once (nanoseconds) and clears its counter; the panel's own clock restarts with them.
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// Inlined across files (LTCG).
__forceinline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Clock_140CF8590
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Enable48(bool bEnable);
    virtual void Enable50(bool bEnable);

    char unk0x08[0x90 - 0x08];
    int n90;                                // 0x90
    char unk0x94[0x144 - 0x94];
    bool bRunning;                          // 0x144
    bool bStarted;                          // 0x145
    char unk0x146[2];
    unsigned long long nFirstStart;         // 0x148

    __forceinline void MarkStarted()
    {
        if (!bStarted)
        {
            nFirstStart = TIME_GetNanoseconds();
        }
        bStarted = true;
    }
};

struct Object_140CDF050;
void sub_0000000140CDF050(Object_140CDF050* pPanel);   // 0x0000000140CDF050
// non-original: file-local with a reader, as the link knew that nobody takes its address
static unsigned long long g_0000000141F64C00;   // 0x0000000141F64C00
unsigned long long GetStart_140CF8590() { return g_0000000141F64C00; }

struct Object_140CF8590
{
    char unk0x00[0x168];
    Clock_140CF8590* pClock168;             // 0x168
    Clock_140CF8590* pClock170;             // 0x170
    Clock_140CF8590* pClock178;             // 0x178
    Object_140CDF050* pPanel;         // 0x180
};

// 0x0000000140CF8590
void sub_0000000140CF8590(Object_140CF8590* pObject)
{
    g_0000000141F64C00 = TIME_GetNanoseconds();
    if (pObject->pClock168)
    {
        pObject->pClock168->Enable48(true);
        pObject->pClock168->Enable50(true);
        pObject->pClock168->MarkStarted();
        pObject->pClock168->n90 = 0;
    }
    if (pObject->pPanel)
        sub_0000000140CDF050(pObject->pPanel);
    if (pObject->pClock170)
    {
        pObject->pClock170->Enable48(true);
        pObject->pClock170->Enable50(true);
        pObject->pClock170->MarkStarted();
        pObject->pClock170->n90 = 0;
    }
    if (pObject->pClock178)
    {
        pObject->pClock178->Enable48(true);
        pObject->pClock178->Enable50(true);
        pObject->pClock178->MarkStarted();
        pObject->pClock178->n90 = 0;
    }
}
