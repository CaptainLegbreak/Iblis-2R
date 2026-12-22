struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
struct String_140035890
{
    char* pData;
    unsigned long long nSize, nCapacity;
    char aBuffer[16];
    String_140035890() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
    String_140035890(const char* p, unsigned long long n) { sub_000000014005CDA0(this, p, n); }
    ~String_140035890() { if (!(nCapacity & 0x8000000000000000ull)) { auto p = pData; sub_0000000140BB4BD0()->Free(p); } }
};
struct Source_14131FF70;
void sub_000000014131FF70(Source_14131FF70* pSource, String_140035890* pText);   // 0x000000014131FF70

struct Bits_14131EC40
{
    unsigned long long aWords[1];
};

// 0x000000014131EC40
unsigned long long sub_000000014131EC40(Source_14131FF70* pSource)
{
    String_140035890 tText;
    sub_000000014131FF70(pSource, &tText);
    String_140035890 tDigits(tText.pData + 1, tText.nSize - 1);
    unsigned long long nBits = 0;
    unsigned long long nCount = tDigits.nSize;
    if (nCount > 64)
        nCount = 64;
    const char* p = tDigits.pData + nCount;
    unsigned long long nMask = 1;
    for (unsigned long long i = 0; i < nCount; ++i, nMask = (nMask << 1) | (nMask >> 63))
    {
        if (*--p == '1')
            (&nBits)[i >> 6] |= nMask;
    }
    return nBits;
}
