// iblis: std:c++17
#include <chrono>
#include <new>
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
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
typedef void (*GetSystemTimeFn_14137C2D0)(D2FileTimeStrc* pTime);
extern GetSystemTimeFn_14137C2D0 g_0000000141D1CA40;   // 0x0000000141D1CA40
inline long long Now_14137C2D0()
{
    D2FileTimeStrc tFile;
    g_0000000141D1CA40(&tFile);
    union { D2FileTimeStrc t; long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    typedef std::chrono::duration<long long, std::ratio<1, 10000000>> Ticks;
    std::chrono::nanoseconds t = Ticks(tValue.n);
    t -= Ticks(116444736000000000ll);
    return t.count();
}
struct GrowArray_1400EDA80;
void* sub_00000001400EDA80(GrowArray_1400EDA80* pArray, unsigned long long nCount);   // 0x00000001400EDA80
struct IntArray_00000001402675C0
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    void push_back(const int& n);
};
void sub_00000001402675C0(IntArray_00000001402675C0* pArray, int* pDest);   // 0x00000001402675C0
inline void IntArray_00000001402675C0::push_back(const int& n)
{
    const unsigned long long nIndex = &n - pData;
    const unsigned long long nOld = nCapacity & 0x7FFFFFFFFFFFFFFF;
    if (nCount == nOld)
    {
        const unsigned long long nNew = nOld + 1;
        if (nNew > nOld)
        {
            int* pNew = static_cast<int*>(sub_00000001400EDA80(reinterpret_cast<GrowArray_1400EDA80*>(this), nNew));
            sub_00000001402675C0(this, pNew);
            nCapacity &= 0x7FFFFFFFFFFFFFFF;
            pData = pNew;
        }
    }
    int* pSlot = pData + nCount;
    if (nIndex < nCount)
        *pSlot = pData[nIndex];
    else
        *pSlot = n;
    ++nCount;
}
struct String_000000014005D060
{
    char a[0x28];

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};
struct Array_14005CE20;
void sub_000000014005CCC0(Array_14005CE20* pArray, unsigned long long nRequired);   // 0x000000014005CCC0
struct TextArray_14137C2D0
{
    String_140035890* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    void push_back(String_140035890&& t)
    {
        const unsigned long long nIndex = &t - pData;
        const unsigned long long nOld = nCapacity & 0x7FFFFFFFFFFFFFFF;
        if (nCount == nOld)
            sub_000000014005CCC0(reinterpret_cast<Array_14005CE20*>(this), nOld + 1);
        String_140035890* pSlot = pData + nCount;
        if (nIndex < nCount)
            new (pSlot) String_000000014005D060(reinterpret_cast<String_000000014005D060&&>(pData[nIndex]));
        else
            new (pSlot) String_000000014005D060(reinterpret_cast<String_000000014005D060&&>(t));
        ++nCount;
    }
};
struct Address_141346120
{
    int nKind;                              // 0x00
    String_140035890 tText;                 // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34
};
struct Service_14137C2D0
{
    char unk0x00[0x38];
    IntArray_00000001402675C0 tDelays;      // 0x38
    TextArray_14137C2D0 tTexts;            // 0x50
};

// What came in from an address: four bytes are a time to answer to, in milliseconds; anything else is kept as text.
// 0x000000014137C2D0
void sub_000000014137C2D0(Service_14137C2D0* pService, Address_141346120 tFrom, const char* pData, unsigned long long nSize)
{
    if (nSize == 4)
        pService->tDelays.push_back((int)(Now_14137C2D0() / 1000000) - *reinterpret_cast<const int*>(pData));
    else
        pService->tTexts.push_back(String_140035890(pData, nSize));
}
