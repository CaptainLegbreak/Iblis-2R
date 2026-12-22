extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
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

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};

void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60

extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0

struct Initializer_0000000140691980
{
    Initializer_0000000140691980()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Child_140691980
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Update();
    char pad08[0x48];
    bool bActive;                           // 0x50
};
struct Children_140691980
{
    Child_140691980** ppData;               // 0x00
    unsigned long long nCount;              // 0x08

    Child_140691980** begin() { return ppData; }
    Child_140691980** end() { return ppData + nCount; }
};
struct Owner_140691980
{
    char pad00[0x58];
    Children_140691980 tChildren;           // 0x58
    char pad68[0x168 - 0x68];
    unsigned long long nTime;               // 0x168
};

// Counts a frame, stamps the owner with the current time in nanoseconds and updates each active child.
// 0x0000000140691980
void sub_0000000140691980(Owner_140691980* pThis)
{
    static Initializer_0000000140691980 s_tInit;
    ++*(int*)g_0000000141F8A0E0;
    pThis->nTime = TIME_GetNanoseconds();
    for (Child_140691980* pChild : pThis->tChildren)
    {
        if (pChild->bActive)
            pChild->Update();
    }
}
