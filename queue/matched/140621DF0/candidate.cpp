extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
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

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0

extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0

struct Initializer_0000000140621DF0
{
    Initializer_0000000140621DF0()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Child_140621DF0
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
struct Children_140621DF0
{
    Child_140621DF0** ppData;               // 0x00
    unsigned long long nCount;              // 0x08

    Child_140621DF0** begin() { return ppData; }
    Child_140621DF0** end() { return ppData + nCount; }
};
struct Owner_140621DF0
{
    char pad00[0x58];
    Children_140621DF0 tChildren;           // 0x58
    char pad68[0x168 - 0x68];
    unsigned long long nTime;               // 0x168
};

// Counts a frame, stamps the owner with the current time in nanoseconds and updates each active child.
// 0x0000000140621DF0
void sub_0000000140621DF0(Owner_140621DF0* pThis)
{
    static Initializer_0000000140621DF0 s_tInit;
    ++*(int*)g_0000000141E9ACD0;
    pThis->nTime = TIME_GetNanoseconds();
    for (Child_140621DF0* pChild : pThis->tChildren)
    {
        if (pChild->bActive)
            pChild->Update();
    }
}
