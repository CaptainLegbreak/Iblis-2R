struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0*,const char*,unsigned long long); // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;
    unsigned long long nSize, nCapacity;
    char aBuffer[16];
    String_1400357E0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
    String_1400357E0(const char* p, unsigned long long n) { sub_000000014005CDB0(this, p, n); }
    ~String_1400357E0() { if (!(nCapacity & 0x8000000000000000ull)) { auto p = pData; sub_0000000140B3AC60()->Free(p); } }
};
struct Source_1412999C0;
void sub_00000001412999C0(Source_1412999C0* pSource, String_1400357E0* pText);   // 0x00000001412999C0

struct Bits_141298690
{
    unsigned long long aWords[1];
};

// 0x0000000141298690
unsigned long long sub_0000000141298690(Source_1412999C0* pSource)
{
    String_1400357E0 tText;
    sub_00000001412999C0(pSource, &tText);
    String_1400357E0 tDigits(tText.pData + 1, tText.nSize - 1);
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
