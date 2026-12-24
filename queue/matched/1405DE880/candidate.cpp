extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int nMilliseconds);
extern const char g_0000000141576DA4[];   // 0x0000000141576DA4

struct IAllocator_1405DE880;
struct IAllocator_1405DE880VTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(IAllocator_1405DE880* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(IAllocator_1405DE880* pAllocator, void* pMemory);
};
struct IAllocator_1405DE880
{
    const IAllocator_1405DE880VTable* pVTable;
};
IAllocator_1405DE880* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator interface, spelled here with only the slots this unit calls

struct String_1400357E0;

// Blizzard's string with a 32-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_1405DE880
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x20];                     // 0x18

    String_1405DE880(const char* pText);
    ~String_1405DE880()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            IAllocator_1405DE880* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVTable->pfFree(pAllocator, p);
        }
    }
};
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

inline String_1405DE880::String_1405DE880(const char* pText)
{
    nSize = 0;
    pData = aBuffer;
    aBuffer[0] = '\0';
    unsigned long long n = strlen(pText);
    nCapacity = 0x1F;
    bNotOwned = 1;
    (reinterpret_cast<String_1400357E0*>(this))->reserve(n);
    if (n)
        memcpy(pData, pText, n);
    pData[n] = '\0';
    nSize = n;
}


// A bus of the sound mixer.
struct Bus_1405DE880
{
    const char* pName;                      // 0x00
    unsigned long long nNameSize;           // 0x08
    char aUnknown10[0x84];
    float fVolume;                          // 0x94
};
struct Array_141527BA0;
extern Array_141527BA0 g_0000000141997420;   // 0x0000000141997420
struct Buses_1405DE880
{
    Bus_1405DE880* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
};
extern int g_0000000141E073D8;   // 0x0000000141E073D8
void sub_00000001405DEA50(int nVolume);   // 0x00000001405DEA50
// iblis: differs the volume is an int, as the function itself has it

inline int Compare(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    const unsigned long long nCommon = nRight >= nLeft ? nLeft : nRight;
    const int nOrder = nCommon ? memcmp(pLeft, pRight, nCommon) : 0;
    return nOrder ? nOrder : (int)nLeft - (int)nRight;
}
inline const Bus_1405DE880* FindBus(const Bus_1405DE880* pBus, const Bus_1405DE880* const pEnd, const String_1405DE880& tName)
{
    while (pBus != pEnd && Compare(pBus->pName, pBus->nNameSize, tName.pData, tName.nSize) != 0)
        ++pBus;
    return pBus;
}
template <class T> inline const T& Clamp_1405DE880(const T& tValue, const T& tLow, const T& tHigh)
{
    return tValue < tLow ? tLow : tHigh < tValue ? tHigh : tValue;
}

template <class T> inline const T& Max_1405DE880(const T& a, const T& b)
{
    return a < b ? b : a;
}

// Fades the master volume out in ten steps or so, as the game shuts its sound down.
// 0x00000001405DE880
void sub_00000001405DE880()
{
    if (g_0000000141E073D8 != 5)
        return;
    int nVolume;
    {
        const String_1405DE880 tName(g_0000000141576DA4);
        const Buses_1405DE880& tBuses = (const Buses_1405DE880&)g_0000000141997420;
        const Bus_1405DE880* const pEnd = tBuses.pData + tBuses.nSize;
        const Bus_1405DE880* const pBus = FindBus(tBuses.pData, pEnd, tName);
        const float fDefault = -1.0f;
        const float* const pVolume = pBus == pEnd ? &fDefault : &pBus->fVolume;
        nVolume = (int)(*pVolume * 255.0f);
    }
    const int nStep = Max_1405DE880(1, nVolume / 9);
    while (nVolume)
    {
        Sleep(20);
        nVolume = Clamp_1405DE880(nVolume, nVolume - nStep, 0);
        sub_00000001405DEA50(nVolume);
    }
}
