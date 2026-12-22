// 0x0000000140B5CCD0  CASC: after a short read, logs it and trims the key's resident span to what was read
void sub_0000000140BD1C10(const char*,int,const char*,int,const char*,...); // 0x0000000140BD1C10
void sub_0000000140BC60B0(void* a0, void* a1, void* a2, int a3);   // 0x0000000140BC60B0

struct Key_140B5CCD0;
struct Request_140B5CCD0
{
    unsigned long long nOffset;             // 0x00
    unsigned int nSize;                     // 0x08
};
struct Span_140B5CCD0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};
struct Range_140B5CCD0
{
    unsigned long long nStart;              // 0x00
    unsigned int nSize;                     // 0x08
};
struct Storage_140B5CCD0;
int sub_0000000140B66580(Storage_140B5CCD0* pThis, const Key_140B5CCD0* pKey, unsigned long long nOffset, Span_140B5CCD0* pSpan);   // 0x0000000140B66580
int sub_0000000140B66AD0(Storage_140B5CCD0* pThis, const Key_140B5CCD0* pKey, unsigned long long nStart, Range_140B5CCD0* pRange, bool bFlag);   // 0x0000000140B66AD0

struct HexKey_140B5CCD0
{
    char sz[0x28];
    explicit HexKey_140B5CCD0(const Key_140B5CCD0* pKey) { sub_0000000140BC60B0(sz, (void*)0x21, (void*)pKey, 16); }
};

// 0x0000000140B5CCD0
void sub_0000000140B5CCD0(Storage_140B5CCD0* pThis, const Key_140B5CCD0* pKey, const Request_140B5CCD0* pRequest, unsigned int nRead)
{
    HexKey_140B5CCD0 tHex(pKey);
    sub_0000000140BD1C10("casc", 4, "<>", 0, "Truncated read for key '%s'. Requested: %u Read: %u.", tHex.sz, pRequest->nSize, nRead);
    Span_140B5CCD0 tSpan;
    if (sub_0000000140B66580(pThis, pKey, 0, &tSpan))
    {
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to get allocated span after truncated read.");
        return;
    }
    Range_140B5CCD0 tRange;
    unsigned long long nStart = pRequest->nOffset + nRead;
    tRange.nStart = nStart;
    tRange.nSize = tSpan.nSize - (unsigned int)nStart;
    if (sub_0000000140B66AD0(pThis, pKey, nStart, &tRange, false))
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to update residency after truncated read.");
}
