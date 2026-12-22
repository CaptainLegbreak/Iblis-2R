extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
extern const char g_0000000141658B34[];   // 0x0000000141658B34

struct IAllocator_14064E370;
struct IAllocator_14064E370VTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(IAllocator_14064E370* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(IAllocator_14064E370* pAllocator, void* pMemory);
};
struct IAllocator_14064E370
{
    const IAllocator_14064E370VTable* pVTable;
};
IAllocator_14064E370* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator interface, spelled here with only the slots this unit calls

struct String_14005CEC0;

// Blizzard's string with a 32-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_14064E370
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x20];                     // 0x18

    String_14064E370(const char* pText);
    ~String_14064E370()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            IAllocator_14064E370* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVTable->pfFree(pAllocator, p);
        }
    }
};
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

inline String_14064E370::String_14064E370(const char* pText)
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

void sub_0000000140650590(String_14064E370* pBus, float fVolume);   // 0x0000000140650590

inline const float& Min_14064E370(const float& a, const float& b)
{
    if (b < a)
        return b;
    return a;
}

inline float Clamp01Unused_14064E370(const float& fValue)
{
    float fOne = 1.0f;
    if (fValue < 0.0f)
        return 0.0f;
    return Min_14064E370(fValue, fOne);
}

template <class T> inline const T& Clamp_14064E370(const T& tValue, const T& tLow, const T& tHigh)
{
    return tValue < tLow ? tLow : tHigh < tValue ? tHigh : tValue;
}

// Sets the master volume from a 0-255 setting, as a fraction clamped to 0..1.
// 0x000000014064E370
void sub_000000014064E370(int nVolume)
{
    float fClamped = Clamp_14064E370((float)nVolume / 255.0f, 0.0f, 1.0f);
    String_14064E370 tBus(g_0000000141658B34);
    sub_0000000140650590(&tBus, fClamped);
}
