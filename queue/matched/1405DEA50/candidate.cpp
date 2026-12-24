extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
extern const char g_0000000141576DA4[];   // 0x0000000141576DA4

struct IAllocator_1405DEA50;
struct IAllocator_1405DEA50VTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(IAllocator_1405DEA50* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(IAllocator_1405DEA50* pAllocator, void* pMemory);
};
struct IAllocator_1405DEA50
{
    const IAllocator_1405DEA50VTable* pVTable;
};
IAllocator_1405DEA50* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator interface, spelled here with only the slots this unit calls

struct String_1400357E0;

// Blizzard's string with a 32-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_1405DEA50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x20];                     // 0x18

    String_1405DEA50(const char* pText);
    ~String_1405DEA50()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            IAllocator_1405DEA50* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVTable->pfFree(pAllocator, p);
        }
    }
};
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

inline String_1405DEA50::String_1405DEA50(const char* pText)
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

void sub_00000001405E0CC0(void* pBus, float fVolume);   // 0x00000001405E0CC0

inline const float& Min_1405DEA50(const float& a, const float& b)
{
    if (b < a)
        return b;
    return a;
}

inline float Clamp01Unused_1405DEA50(const float& fValue)
{
    float fOne = 1.0f;
    if (fValue < 0.0f)
        return 0.0f;
    return Min_1405DEA50(fValue, fOne);
}

template <class T> inline const T& Clamp_1405DEA50(const T& tValue, const T& tLow, const T& tHigh)
{
    return tValue < tLow ? tLow : tHigh < tValue ? tHigh : tValue;
}

// Sets the master volume from a 0-255 setting, as a fraction clamped to 0..1.
// 0x00000001405DEA50
void sub_00000001405DEA50(int nVolume)
{
    float fClamped = Clamp_1405DEA50((float)nVolume / 255.0f, 0.0f, 1.0f);
    String_1405DEA50 tBus(g_0000000141576DA4);
    sub_00000001405E0CC0(&tBus, fClamped);
}
