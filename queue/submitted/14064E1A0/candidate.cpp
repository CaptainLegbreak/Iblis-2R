extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int nMilliseconds);
extern const char g_0000000141658B34[];   // 0x0000000141658B34

struct IAllocator_14064E1A0;
struct IAllocator_14064E1A0VTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(IAllocator_14064E1A0* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(IAllocator_14064E1A0* pAllocator, void* pMemory);
};
struct IAllocator_14064E1A0
{
    const IAllocator_14064E1A0VTable* pVTable;
};
IAllocator_14064E1A0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator interface, spelled here with only the slots this unit calls

struct String_14005CEC0;

// Blizzard's string with a 32-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_14064E1A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x20];                     // 0x18

    String_14064E1A0(const char* pText);
    ~String_14064E1A0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            IAllocator_14064E1A0* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVTable->pfFree(pAllocator, p);
        }
    }
};
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

inline String_14064E1A0::String_14064E1A0(const char* pText)
{
    nSize = 0;
    pData = aBuffer;
    aBuffer[0] = '\0';
    unsigned long long n = strlen(pText);
    nCapacity = 0x1F;
    bNotOwned = 1;
    sub_000000014005CEC0(reinterpret_cast<String_14005CEC0*>(this), n);
    if (n)
        memcpy(pData, pText, n);
    pData[n] = '\0';
    nSize = n;
}


// A bus of the sound mixer.
struct Bus_14064E1A0
{
    const char* pName;                      // 0x00
    unsigned long long nNameSize;           // 0x08
    char aUnknown10[0x84];
    float fVolume;                          // 0x94
};
struct Array_1415B6320;
extern Array_1415B6320 g_0000000141A86620;   // 0x0000000141A86620
struct Buses_14064E1A0
{
    Bus_14064E1A0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
};
extern int g_0000000141EF6698;   // 0x0000000141EF6698
void sub_000000014064E370(int nVolume);   // 0x000000014064E370
// iblis: differs the volume is an int, as the function itself has it

inline int Compare(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    const unsigned long long nCommon = nRight >= nLeft ? nLeft : nRight;
    const int nOrder = nCommon ? memcmp(pLeft, pRight, nCommon) : 0;
    return nOrder ? nOrder : (int)nLeft - (int)nRight;
}
inline const Bus_14064E1A0* FindBus(const Bus_14064E1A0* pBus, const Bus_14064E1A0* const pEnd, const String_14064E1A0& tName)
{
    while (pBus != pEnd && Compare(pBus->pName, pBus->nNameSize, tName.pData, tName.nSize) != 0)
        ++pBus;
    return pBus;
}
template <class T> inline const T& Clamp_14064E1A0(const T& tValue, const T& tLow, const T& tHigh)
{
    return tValue < tLow ? tLow : tHigh < tValue ? tHigh : tValue;
}

template <class T> inline const T& Max_14064E1A0(const T& a, const T& b)
{
    return a < b ? b : a;
}

// Fades the master volume out in ten steps or so, as the game shuts its sound down.
// 0x000000014064E1A0
void sub_000000014064E1A0()
{
    if (g_0000000141EF6698 != 5)
        return;
    int nVolume;
    {
        const String_14064E1A0 tName(g_0000000141658B34);
        const Buses_14064E1A0& tBuses = (const Buses_14064E1A0&)g_0000000141A86620;
        const Bus_14064E1A0* const pEnd = tBuses.pData + tBuses.nSize;
        const Bus_14064E1A0* const pBus = FindBus(tBuses.pData, pEnd, tName);
        const float fDefault = -1.0f;
        const float* const pVolume = pBus == pEnd ? &fDefault : &pBus->fVolume;
        nVolume = (int)(*pVolume * 255.0f);
    }
    const int nStep = Max_14064E1A0(1, nVolume / 9);
    while (nVolume)
    {
        Sleep(20);
        nVolume = Clamp_14064E1A0(nVolume, nVolume - nStep, 0);
        sub_000000014064E370(nVolume);
    }
}
